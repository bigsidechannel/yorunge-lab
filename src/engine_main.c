#include "controls/controls.h"
#include "display/display.h"
#include "sound/sound.h"
#include <math.h>
#include <stdio.h>

static const char *PROFILE_FILE = "yorunge_profil.dat";

static MtGamepadButton map_sdl_gamepad_button(Uint8 button) {
  switch (button) {
  case SDL_GAMEPAD_BUTTON_SOUTH:
    return MT_PAD_SOUTH;
  case SDL_GAMEPAD_BUTTON_EAST:
    return MT_PAD_EAST;
  case SDL_GAMEPAD_BUTTON_WEST:
    return MT_PAD_WEST;
  case SDL_GAMEPAD_BUTTON_NORTH:
    return MT_PAD_NORTH;
  case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
    return MT_PAD_LEFT_SHOULDER;
  case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
    return MT_PAD_RIGHT_SHOULDER;
  case SDL_GAMEPAD_BUTTON_START:
    return MT_PAD_START;
  case SDL_GAMEPAD_BUTTON_BACK:
    return MT_PAD_BACK;
  case SDL_GAMEPAD_BUTTON_DPAD_UP:
    return MT_PAD_DPAD_UP;
  case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
    return MT_PAD_DPAD_DOWN;
  case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
    return MT_PAD_DPAD_LEFT;
  case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
    return MT_PAD_DPAD_RIGHT;
  default:
    return (MtGamepadButton)0;
  }
}

static bool resolve_asset_root(char *out, size_t cap) {
  const char *base = SDL_GetBasePath();
  if (base) {
    if (SDL_snprintf(out, cap, "%sassets", base) < (int)cap) {
      SDL_PathInfo info;
      if (SDL_GetPathInfo(out, &info) && info.type == SDL_PATHTYPE_DIRECTORY)
        return true;
    }
  }
  SDL_PathInfo info;
  if (SDL_GetPathInfo("assets", &info) && info.type == SDL_PATHTYPE_DIRECTORY) {
    SDL_strlcpy(out, "assets", cap);
    return true;
  }
  out[0] = '\0';
  return false;
}

static bool smoke_step(Controls *controls, Game *game, int frame) {
  if (frame == 0)
    return true;
  if (frame == 1 && controls_key(controls, SDLK_SPACE, false,
                                 controls->last_ns) != MT_SUCCESS)
    return false;
  for (int i = 0; i < (frame == 1 ? 10 : 60); ++i)
    controls_frame(controls, game, controls->last_ns + 50000000, false);
  return frame == 1 ? game->state == FLIGHT : game->count == 1;
}

static void open_existing_gamepads(Controls *controls, SDL_Gamepad **pads,
                                   int *pad_count, int pad_cap) {
  int count = 0;
  SDL_JoystickID *ids = SDL_GetGamepads(&count);
  if (!ids)
    return;
  for (int i = 0; i < count && *pad_count < pad_cap; ++i) {
    SDL_Gamepad *gp = SDL_OpenGamepad(ids[i]);
    if (gp) {
      pads[(*pad_count)++] = gp;
      (void)controls_gamepad_connect(controls, (uint32_t)ids[i]);
    }
  }
  SDL_free(ids);
}

static bool run(Display *d, Controls *controls, Sound *sound, bool smoke) {
  Game game = game_start();
  if (!smoke)
    (void)game_load_profile(&game, PROFILE_FILE);
  SDL_Gamepad *pads[MT_GAMEPADS] = {0};
  int pad_count = 0;
  const bool gamepad_ready = !smoke && SDL_InitSubSystem(SDL_INIT_GAMEPAD);
  if (gamepad_ready)
    open_existing_gamepads(controls, pads, &pad_count, MT_GAMEPADS);
  int frames = 0;
  bool redraw = true, retry = false, ok = true;
  double drag_start_x = 0.0, drag_start_y = 0.0;
  const uint64_t start = mt_time_ns();
  uint64_t last_fx_ns = start;
  for (;;) {
    if (smoke && mt_time_ns() - start > UINT64_C(15000000000)) {
      ok = false;
      break;
    }
    SDL_Event event;
    // Varsayılan mt_window_poll ok tekrarlarını süzer. Tek olay
    // kuyruğunu doğrudan okuyarak SDL tekrar zamanlarını koru.
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT ||
          event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
          (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)) {
        ok = !smoke;
        goto done;
      }
      if (!smoke && event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_S && !event.key.repeat) {
          const bool muted = sound_toggle_mute(sound);
          SDL_Log("Ses: %s", muted ? "kapalı" : "açık");
        } else if (event.key.key == SDLK_K && !event.key.repeat) {
          const bool saved = controls_save_replay(controls, "yorunge_replay.mtrep");
          SDL_Log("Tekrar kaydı: %s", saved ? "yorunge_replay.mtrep" : "hata");
        } else if (event.key.key == SDLK_V && !event.key.repeat) {
          Game replayed = {0};
          size_t ev_count = 0;
          if (controls_replay_file("yorunge_replay.mtrep", &replayed, &ev_count))
            SDL_Log("Tekrar doğrulandı: %zu olay, görev=%d, puan=%d", ev_count,
                    replayed.level + 1, replayed.total_score);
          else
            SDL_Log("Tekrar dosyası bulunamadı veya geçersiz");
        } else if (controls_key(controls, event.key.key, event.key.repeat,
                                event.key.timestamp) != MT_SUCCESS) {
          ok = false;
          goto done;
        }
      }
      if (gamepad_ready && event.type == SDL_EVENT_GAMEPAD_ADDED) {
        const SDL_JoystickID id = event.gdevice.which;
        if (pad_count < MT_GAMEPADS) {
          SDL_Gamepad *gp = SDL_OpenGamepad(id);
          if (gp) {
            pads[pad_count++] = gp;
            (void)controls_gamepad_connect(controls, (uint32_t)id);
          }
        }
      } else if (gamepad_ready && event.type == SDL_EVENT_GAMEPAD_REMOVED) {
        const SDL_JoystickID id = event.gdevice.which;
        (void)controls_gamepad_disconnect(controls, (uint32_t)id,
                                          event.gdevice.timestamp);
        for (int i = 0; i < pad_count; ++i) {
          if (SDL_GetGamepadID(pads[i]) == id) {
            SDL_CloseGamepad(pads[i]);
            pads[i] = pads[--pad_count];
            break;
          }
        }
      } else if (gamepad_ready && event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        const MtGamepadButton btn = map_sdl_gamepad_button(event.gbutton.button);
        if (btn && controls_gamepad(controls, (uint32_t)event.gbutton.which,
                                    btn, event.gbutton.timestamp) !=
                       MT_SUCCESS) {
          ok = false;
          goto done;
        }
      }
      if (!smoke && event.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
          event.button.button == SDL_BUTTON_LEFT) {
        double px = 0.0, py = 0.0;
        if (display_window_to_canvas(d, event.button.windowID, event.button.x, event.button.y, &px,
                                     &py)) {
          if (game.menu) {
            int hit = menu_hit_mission(px, py);
            if (hit == LEVELS) {
              start_endless(&game, 0);
              redraw = true;
            } else if (hit == LEVELS + 1) {
              start_daily(&game, 0);
              redraw = true;
            } else if (hit >= 0) {
              select_mission(&game, hit);
              redraw = true;
            }
          } else if (launch_button_hit(px, py)) {
            const State sb = game.state;
            launch(&game);
            sound_on_transition(sound, sb, game.state);
            redraw = true;
          } else if (px >= 32.0 && px <= 844.0 && py >= 94.0 && py <= 542.0 &&
                     game.state != FLIGHT && game.state != COMPLETE) {
            game.dragging_aim = true;
            drag_start_x = px;
            drag_start_y = py;
            aim_from_screen(&game, px, py);
            redraw = true;
          }
        }
      } else if (!smoke && event.type == SDL_EVENT_MOUSE_MOTION &&
                 game.dragging_aim) {
        double px = 0.0, py = 0.0;
        if (display_window_to_canvas(d, event.motion.windowID, event.motion.x, event.motion.y, &px,
                                     &py)) {
          aim_from_screen(&game, px, py);
          redraw = true;
        }
      } else if (!smoke && event.type == SDL_EVENT_MOUSE_BUTTON_UP &&
                 event.button.button == SDL_BUTTON_LEFT && game.dragging_aim) {
        double px = 0.0, py = 0.0;
        game.dragging_aim = false;
        if (display_window_to_canvas(d, event.button.windowID, event.button.x, event.button.y, &px,
                                     &py)) {
          aim_from_screen(&game, px, py);
          if (hypot(px - drag_start_x, py - drag_start_y) >= 12.0) {
            const State sb = game.state;
            launch(&game);
            sound_on_transition(sound, sb, game.state);
          }
        }
        redraw = true;
      }
      if (display_event(d, &event))
        retry = true;
    }
    bool minimized = mt_window_minimized(d->window);
    if (!smoke) {
      const uint64_t now_ns = mt_time_ns();
      const uint64_t dt_ns =
          now_ns > last_fx_ns ? (now_ns - last_fx_ns > UINT64_C(50000000)
                                     ? UINT64_C(50000000)
                                     : now_ns - last_fx_ns)
                              : 0;
      last_fx_ns = now_ns;
      const State before = game.state;
      const int before_stars = game.stars_collected;
      const int before_bounces = game.bounces;
      const bool before_well = game.in_well;
      redraw |= controls_frame(controls, &game, now_ns, minimized);
      if (game.bounces > before_bounces)
        sound_on_bounce(sound);
      if (!before_well && game.in_well)
        sound_on_well(sound);
      if (game.stars_collected > before_stars)
        sound_on_star(sound);
      sound_on_transition(sound, before, game.state);
      sound_collect(sound);
      if (!minimized && display_fx_step(d, &game, before, before_stars,
                                        before_bounces, before_well, dt_ns))
        retry = true;
    }
    if (minimized) {
      mt_delay_ms(80);
      continue;
    }
    if (redraw) {
      if (smoke && !smoke_step(controls, &game, frames)) {
        ok = false;
        break;
      }
      if (display_update(d, &game) != MT_SUCCESS) {
        ok = false;
        break;
      }
      redraw = false;
      retry = true;
    }
    if (retry) {
      if (display_present(d, &retry, NULL) != MT_SUCCESS) {
        ok = false;
        break;
      }
      if (smoke && !retry) {
        if (++frames == 3) {
          ok = true;
          break;
        }
        redraw = true;
      }
    }
    mt_delay_ms(16);
  }
done:
  if (!smoke)
    (void)game_save_profile(&game, PROFILE_FILE);
  for (int i = 0; i < pad_count; ++i)
    SDL_CloseGamepad(pads[i]);
  if (gamepad_ready)
    SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
  return ok;
}

int main(int argc, char **argv) {
  if (argc == 2 && SDL_strcmp(argv[1], "--engine-version") == 0) {
    printf("mathot %s\n", mt_version());
    return 0;
  }
  const bool smoke = argc == 2 && SDL_strcmp(argv[1], "--smoke") == 0;
  SDL_Log("mathot %s", mt_version());
  Display display = {0};
  Controls controls = {0};
  Sound sound = {0};
  char asset_root[1024] = {0};
  if (!smoke && resolve_asset_root(asset_root, sizeof asset_root))
    (void)sound_init(&sound, asset_root, MT_AUDIO_DEVICE);
  bool ok = display_open(&display) == MT_SUCCESS &&
            controls_init(&controls, mt_time_ns()) == MT_SUCCESS &&
            run(&display, &controls, &sound, smoke);
  if (!ok)
    SDL_Log("Oyun döngüsü tamamlanamadı");
  sound_close(&sound);
  controls_shutdown(&controls);
  display_close(&display);
  return ok ? 0 : 1;
}
