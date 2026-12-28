#include "controls/controls.h"
#include "display/display.h"
#include "sound/sound.h"
#include "storage/storage.h"
#include <math.h>
#include <mathot/events.h>
#include <stdio.h>
#include <stdlib.h>

static const char *PROFILE_MTSAVE = "yorunge_profil.mtsave";
static const char *PROFILE_LEGACY = "yorunge_profil.dat";
static const char *WORKSHOP_MTSAVE = "yorunge_atolye.mtsave";

enum {
  YL_EV_LAUNCH = 1,
  YL_EV_STAR = 2,
  YL_EV_BOUNCE = 3,
  YL_EV_WELL = 4,
  YL_EV_HIT = 5,
  YL_EV_BLOCK = 6,
  YL_EV_MISS = 7,
  YL_EV_COMPLETE = 8
};

static void sound_bus_handler(MtBusEvent ev, void *user_data) {
  Sound *sound = (Sound *)user_data;
  if (!sound)
    return;
  switch (ev.type) {
  case YL_EV_LAUNCH:
    sound_on_transition(sound, AIM, FLIGHT);
    break;
  case YL_EV_STAR:
    sound_on_star(sound);
    break;
  case YL_EV_BOUNCE:
    sound_on_bounce(sound);
    break;
  case YL_EV_WELL:
    sound_on_well(sound);
    break;
  case YL_EV_HIT:
    sound_on_transition(sound, FLIGHT, HIT);
    break;
  case YL_EV_BLOCK:
    sound_on_transition(sound, FLIGHT, BLOCKED);
    break;
  case YL_EV_MISS:
    sound_on_transition(sound, FLIGHT, MISS);
    break;
  case YL_EV_COMPLETE:
    sound_on_transition(sound, FLIGHT, COMPLETE);
    break;
  default:
    break;
  }
}

static void publish_state_change(MtEventBus *bus, State before, State after) {
  if (before != FLIGHT && after == FLIGHT)
    (void)mt_event_bus_publish(bus, (MtBusEvent){.type = YL_EV_LAUNCH});
  else if (before == FLIGHT && after == HIT)
    (void)mt_event_bus_publish(bus, (MtBusEvent){.type = YL_EV_HIT});
  else if (before == FLIGHT && after == BLOCKED)
    (void)mt_event_bus_publish(bus, (MtBusEvent){.type = YL_EV_BLOCK});
  else if (before == FLIGHT && after == MISS)
    (void)mt_event_bus_publish(bus, (MtBusEvent){.type = YL_EV_MISS});
  else if (before == FLIGHT && after == COMPLETE)
    (void)mt_event_bus_publish(bus, (MtBusEvent){.type = YL_EV_COMPLETE});
}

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

static int cmp_double(const void *a, const void *b) {
  double da = *(const double *)a;
  double db = *(const double *)b;
  return (da > db) - (da < db);
}

static bool run_bench(Display *d) {
  enum { WARMUP = 15, SAMPLES = 180 };
  double times[SAMPLES];
  Game g = game_start();
  select_mission(&g, 8);
  g.angle = 42;
  g.speed = 10;
  launch(&g);
  for (int i = 0; i < WARMUP + SAMPLES; ++i) {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
      if (ev.type == SDL_EVENT_QUIT)
        return false;
      display_event(d, &ev);
    }
    if (g.state != FLIGHT) {
      select_mission(&g, 8);
      g.angle = 42;
      g.speed = 10;
      launch(&g);
    }
    State prev_s = g.state;
    int prev_st = g.stars_collected;
    int prev_b = g.bounces;
    bool prev_w = g.in_well;
    advance(&g, 0.016);
    g.target_light = storage_compute_target_light(&g);
    (void)display_fx_step(d, &g, prev_s, prev_st, prev_b, prev_w,
                          UINT64_C(16000000));
    uint64_t t0 = mt_time_ns();
    if (display_update(d, &g) != MT_SUCCESS)
      return false;
    bool retry = true;
    int tries = 0;
    while (retry && tries < 8) {
      if (display_present(d, &retry, NULL) != MT_SUCCESS)
        return false;
      ++tries;
    }
    uint64_t t1 = mt_time_ns();
    if (i >= WARMUP)
      times[i - WARMUP] = (double)(t1 - t0) * 1e-6;
  }
  qsort(times, SAMPLES, sizeof(double), cmp_double);
  printf("BENCH_ENGINE mathot=%s frames=%d median_ms=%.3f p95_ms=%.3f "
         "min_ms=%.3f max_ms=%.3f\n",
         mt_version(), SAMPLES, times[SAMPLES / 2],
         times[(SAMPLES * 95) / 100], times[0], times[SAMPLES - 1]);
  return true;
}

static bool handle_sandbox_toolbar(Game *game, int btn) {
  if (btn >= 0 && btn <= 5) {
    sandbox_set_tool(game, btn);
    return true;
  }
  if (btn == 6) {
    sandbox_toggle_well_sign(game);
    return true;
  }
  if (btn == 7) {
    sandbox_clear_obstacles(game);
    return true;
  }
  if (btn == 8) {
    bool ok = storage_save_sandbox(game, WORKSHOP_MTSAVE);
    game->sandbox_dirty = !ok;
    game->sandbox_notice = ok ? 1 : 4;
    SDL_Log(ok ? "Atölye görevi kaydedildi: %s"
               : "Atölye görevi kaydedilemedi: %s",
            WORKSHOP_MTSAVE);
    return true;
  }
  if (btn == 9) {
    bool ok = storage_load_sandbox(game, WORKSHOP_MTSAVE);
    if (!ok)
      game->sandbox_notice = 4;
    SDL_Log(ok ? "Atölye görevi yüklendi: %s"
               : "Atölye görevi yüklenemedi: %s",
            WORKSHOP_MTSAVE);
    return true;
  }
  if (btn == 10) {
    sandbox_reset_default(game);
    return true;
  }
  return false;
}

static bool run(Display *d, Controls *controls, Sound *sound, bool smoke) {
  MtEventBus bus;
  mt_event_bus_init(&bus);
  (void)mt_event_bus_subscribe(
      &bus, (MtEventSubSpec){.event_type = MT_EVENT_TYPE_ANY,
                             .handler = sound_bus_handler,
                             .user_data = sound});

  Game game = game_start();
  if (!smoke) {
    if (!storage_load_profile(&game, PROFILE_MTSAVE))
      (void)game_load_profile(&game, PROFILE_LEGACY);
    (void)storage_load_sandbox(&game, WORKSHOP_MTSAVE);
    game.sandbox_notice = 0;
  }
  game.target_light = storage_compute_target_light(&game);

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
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT ||
          event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
          (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)) {
        ok = !smoke;
        goto done;
      }
      if (!smoke && event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_S && !event.key.repeat) {
          bool muted = sound_toggle_mute(sound);
          SDL_Log("Ses %s", muted ? "kapalı" : "açık");
        } else if (event.key.key == SDLK_K && !event.key.repeat) {
          bool saved = controls_save_replay(controls, "yorunge_tekrar.mtrep");
          SDL_Log(saved ? "Tekrar kaydı yazıldı: yorunge_tekrar.mtrep"
                        : "Tekrar kaydı yazılamadı");
        } else if (event.key.key == SDLK_V && !event.key.repeat) {
          Game replayed = {0};
          size_t ev_count = 0;
          if (controls_replay_file("yorunge_tekrar.mtrep", &replayed,
                                   &ev_count)) {
            SDL_Log("Tekrar doğrulandı: %zu olay, %d atış, %d puan", ev_count,
                    replayed.count, replayed.total_score);
          } else {
            SDL_Log("Tekrar dosyası bulunamadı veya bozuk");
          }
        } else if (game.sandbox_mode && event.key.key == SDLK_O &&
                   !event.key.repeat) {
          redraw |= handle_sandbox_toolbar(&game, 8);
        } else if (game.sandbox_mode && event.key.key == SDLK_U &&
                   !event.key.repeat) {
          redraw |= handle_sandbox_toolbar(&game, 9);
        } else if (controls_key(controls, event.key.key, event.key.repeat,
                                event.key.timestamp) != MT_SUCCESS) {
          ok = false;
          goto done;
        }
      } else if (!smoke && event.type == SDL_EVENT_GAMEPAD_ADDED &&
                 pad_count < MT_GAMEPADS) {
        SDL_Gamepad *gp = SDL_OpenGamepad(event.gdevice.which);
        if (gp) {
          pads[pad_count++] = gp;
          (void)controls_gamepad_connect(controls,
                                         (uint32_t)event.gdevice.which);
        }
      } else if (!smoke && event.type == SDL_EVENT_GAMEPAD_REMOVED) {
        for (int i = 0; i < pad_count; ++i) {
          if (SDL_GetGamepadID(pads[i]) == event.gdevice.which) {
            SDL_CloseGamepad(pads[i]);
            pads[i] = pads[--pad_count];
            break;
          }
        }
        (void)controls_gamepad_disconnect(
            controls, (uint32_t)event.gdevice.which, event.gdevice.timestamp);
      } else if (!smoke && event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        MtGamepadButton btn = map_sdl_gamepad_button(event.gbutton.button);
        if (btn != (MtGamepadButton)0 &&
            controls_gamepad(controls, (uint32_t)event.gbutton.which, btn,
                             event.gbutton.timestamp) != MT_SUCCESS) {
          ok = false;
          goto done;
        }
      } else if (!smoke && event.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
                 event.button.button == SDL_BUTTON_LEFT) {
        double px = 0.0, py = 0.0;
        if (display_window_to_canvas(d, event.button.windowID, event.button.x,
                                     event.button.y, &px, &py)) {
          if (game.menu) {
            int hit = menu_hit_mission(px, py);
            if (hit == LEVELS) {
              start_endless(&game, 0);
              redraw = true;
            } else if (hit == LEVELS + 1) {
              start_daily(&game, 0);
              redraw = true;
            } else if (hit == LEVELS + 2) {
              start_sandbox(&game);
              redraw = true;
            } else if (hit >= 0) {
              select_mission(&game, hit);
              redraw = true;
            }
          } else if (game.sandbox_mode && sandbox_hit_toolbar(px, py) >= 0) {
            redraw |=
                handle_sandbox_toolbar(&game, sandbox_hit_toolbar(px, py));
          } else if (launch_button_hit(px, py)) {
            const State sb = game.state;
            launch(&game);
            publish_state_change(&bus, sb, game.state);
            redraw = true;
          } else if (game.sandbox_mode && game.sandbox_tool != SB_TOOL_AIM &&
                     px >= 82.0 && px <= 802.0 && py >= 124.0 && py <= 484.0) {
            if (sandbox_apply_screen(&game, px, py))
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
        if (display_window_to_canvas(d, event.motion.windowID, event.motion.x,
                                     event.motion.y, &px, &py)) {
          aim_from_screen(&game, px, py);
          redraw = true;
        }
      } else if (!smoke && event.type == SDL_EVENT_MOUSE_BUTTON_UP &&
                 event.button.button == SDL_BUTTON_LEFT && game.dragging_aim) {
        double px = 0.0, py = 0.0;
        game.dragging_aim = false;
        if (display_window_to_canvas(d, event.button.windowID, event.button.x,
                                     event.button.y, &px, &py)) {
          aim_from_screen(&game, px, py);
          if (hypot(px - drag_start_x, py - drag_start_y) >= 12.0) {
            const State sb = game.state;
            launch(&game);
            publish_state_change(&bus, sb, game.state);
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
        (void)mt_event_bus_publish(&bus, (MtBusEvent){.type = YL_EV_BOUNCE});
      if (!before_well && game.in_well)
        (void)mt_event_bus_publish(&bus, (MtBusEvent){.type = YL_EV_WELL});
      if (game.stars_collected > before_stars)
        (void)mt_event_bus_publish(&bus, (MtBusEvent){.type = YL_EV_STAR});
      publish_state_change(&bus, before, game.state);
      (void)mt_event_bus_dispatch(&bus, NULL);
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
      game.target_light = storage_compute_target_light(&game);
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
  if (!smoke) {
    (void)storage_save_profile(&game, PROFILE_MTSAVE);
    (void)game_save_profile(&game, PROFILE_LEGACY);
  }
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
  const bool bench = argc == 2 && SDL_strcmp(argv[1], "--bench") == 0;
  SDL_Log("mathot %s", mt_version());
  Display display = {0};
  Controls controls = {0};
  Sound sound = {0};
  char asset_root[1024] = {0};
  if (!smoke && !bench && resolve_asset_root(asset_root, sizeof asset_root))
    (void)sound_init(&sound, asset_root, MT_AUDIO_DEVICE);
  bool ok = display_open(&display) == MT_SUCCESS &&
            controls_init(&controls, mt_time_ns()) == MT_SUCCESS &&
            (bench ? run_bench(&display)
                   : run(&display, &controls, &sound, smoke));
  if (!ok)
    SDL_Log("Oyun döngüsü tamamlanamadı");
  sound_close(&sound);
  controls_shutdown(&controls);
  display_close(&display);
  return ok ? 0 : 1;
}
