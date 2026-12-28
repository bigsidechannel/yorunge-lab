#include "view.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <vulkan/vulkan.h>

static const char *WORKSHOP_TEXT = "yorunge_atolye.ylw";

static int cmp_double(const void *a, const void *b) {
  double da = *(const double *)a;
  double db = *(const double *)b;
  return (da > db) - (da < db);
}

static bool handle_sandbox_toolbar(Game *g, int btn) {
  if (btn >= 0 && btn <= 5) {
    sandbox_set_tool(g, btn);
    return true;
  }
  if (btn == 6) {
    sandbox_toggle_well_sign(g);
    return true;
  }
  if (btn == 7) {
    sandbox_clear_obstacles(g);
    return true;
  }
  if (btn == 8) {
    bool ok = game_save_sandbox_text(g, WORKSHOP_TEXT);
    g->sandbox_dirty = !ok;
    g->sandbox_notice = ok ? 1 : 4;
    return true;
  }
  if (btn == 9) {
    bool ok = game_load_sandbox_text(g, WORKSHOP_TEXT);
    if (!ok)
      g->sandbox_notice = 4;
    return true;
  }
  if (btn == 10) {
    sandbox_reset_default(g);
    return true;
  }
  return false;
}

static void key(Game *g, SDL_Keycode code, bool repeat) {
  if (!repeat && g->sandbox_mode && !g->menu) {
    if (code >= SDLK_1 && code <= SDLK_6) {
      sandbox_set_tool(g, (int)(code - SDLK_1));
      return;
    }
    if (code == SDLK_X) {
      sandbox_toggle_well_sign(g);
      return;
    }
    if (code == SDLK_Z) {
      sandbox_clear_obstacles(g);
      return;
    }
    if (code == SDLK_O) {
      (void)handle_sandbox_toolbar(g, 8);
      return;
    }
    if (code == SDLK_U) {
      (void)handle_sandbox_toolbar(g, 9);
      return;
    }
  }
  switch (code) {
  case SDLK_LEFT:
    adjust(g, -1, 0);
    break;
  case SDLK_RIGHT:
    adjust(g, 1, 0);
    break;
  case SDLK_UP:
    adjust(g, 0, 1);
    break;
  case SDLK_DOWN:
    adjust(g, 0, -1);
    break;
  case SDLK_RETURN:
  case SDLK_SPACE:
    if (!repeat)
      launch(g);
    break;
  case SDLK_M:
    if (!repeat)
      toggle_menu(g);
    break;
  case SDLK_R:
    if (!repeat)
      reset_mission(g);
    break;
  case SDLK_F:
    if (!repeat)
      cycle_speed_filter(g);
    break;
  case SDLK_1:
    if (!repeat)
      select_mission(g, 0);
    break;
  case SDLK_2:
    if (!repeat)
      select_mission(g, 1);
    break;
  case SDLK_3:
    if (!repeat)
      select_mission(g, 2);
    break;
  case SDLK_4:
    if (!repeat)
      select_mission(g, 3);
    break;
  case SDLK_5:
    if (!repeat)
      select_mission(g, 4);
    break;
  case SDLK_6:
    if (!repeat)
      select_mission(g, 5);
    break;
  case SDLK_7:
    if (!repeat)
      select_mission(g, 6);
    break;
  case SDLK_8:
    if (!repeat)
      select_mission(g, 7);
    break;
  case SDLK_T:
    if (!repeat)
      toggle_guide(g);
    break;
  case SDLK_9:
    if (!repeat)
      select_mission(g, 8);
    break;
  case SDLK_0:
    if (!repeat)
      select_mission(g, 9);
    break;
  case SDLK_MINUS:
    if (!repeat)
      select_mission(g, 10);
    break;
  case SDLK_EQUALS:
    if (!repeat)
      select_mission(g, 11);
    break;
  case SDLK_L:
    if (!repeat)
      toggle_language(g);
    break;
  case SDLK_C:
    if (!repeat)
      toggle_color_mode(g);
    break;
  case SDLK_G:
    if (!repeat)
      cycle_gravity(g);
    break;
  case SDLK_W:
    if (!repeat)
      cycle_wind(g);
    break;
  case SDLK_P:
    if (!repeat)
      replay_last_shot(g);
    break;
  case SDLK_E:
    if (!repeat)
      game_export_csv(g, "yorunge_deney.csv");
    break;
  case SDLK_N:
    if (!repeat)
      start_endless(g, 0);
    break;
  case SDLK_D:
    if (!repeat)
      start_daily(g, 0);
    break;
  case SDLK_B:
    if (!repeat)
      start_sandbox(g);
    break;
  }
}

static void gamepad_button(Game *g, Uint8 button) {
  switch (button) {
  case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
    adjust(g, -1, 0);
    break;
  case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
    adjust(g, 1, 0);
    break;
  case SDL_GAMEPAD_BUTTON_DPAD_UP:
    adjust(g, 0, 1);
    break;
  case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
    adjust(g, 0, -1);
    break;
  case SDL_GAMEPAD_BUTTON_SOUTH:
    launch(g);
    break;
  case SDL_GAMEPAD_BUTTON_EAST:
  case SDL_GAMEPAD_BUTTON_START:
    toggle_menu(g);
    break;
  case SDL_GAMEPAD_BUTTON_WEST:
    cycle_speed_filter(g);
    break;
  case SDL_GAMEPAD_BUTTON_NORTH:
    reset_mission(g);
    break;
  case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
    cycle_gravity(g);
    break;
  case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
    cycle_wind(g);
    break;
  case SDL_GAMEPAD_BUTTON_BACK:
    toggle_guide(g);
    break;
  }
}

static bool run_bench(SDL_Renderer *renderer, SDL_Texture *texture) {
  enum { WARMUP = 15, SAMPLES = 180 };
  double times[SAMPLES];
  if (!SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT,
                                        SDL_LOGICAL_PRESENTATION_LETTERBOX))
    return false;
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
    }
    if (g.state != FLIGHT) {
      select_mission(&g, 8);
      g.angle = 42;
      g.speed = 10;
      launch(&g);
    }
    advance(&g, 0.016);
    Uint64 t0 = SDL_GetTicksNS();
    if (!view_draw(renderer, texture, &g) || !SDL_RenderPresent(renderer))
      return false;
    Uint64 t1 = SDL_GetTicksNS();
    if (i >= WARMUP)
      times[i - WARMUP] = (double)(t1 - t0) * 1e-6;
  }
  qsort(times, SAMPLES, sizeof(double), cmp_double);
  printf("BENCH_PROTO frames=%d median_ms=%.3f p95_ms=%.3f min_ms=%.3f "
         "max_ms=%.3f\n",
         SAMPLES, times[SAMPLES / 2], times[(SAMPLES * 95) / 100], times[0],
         times[SAMPLES - 1]);
  return true;
}

static bool run(SDL_Window *window, SDL_Renderer *renderer,
                SDL_Texture *texture, bool smoke) {
  VkPhysicalDevice gpu = SDL_GetPointerProperty(
      SDL_GetRendererProperties(renderer),
      SDL_PROP_RENDERER_VULKAN_PHYSICAL_DEVICE_POINTER, NULL);
  if (!gpu)
    return SDL_SetError("Vulkan fiziksel aygıtı bulunamadı");
  VkPhysicalDeviceProperties props;
  vkGetPhysicalDeviceProperties(gpu, &props);
  SDL_Log("Vulkan %u.%u | %s", VK_API_VERSION_MAJOR(props.apiVersion),
          VK_API_VERSION_MINOR(props.apiVersion), props.deviceName);
  if (!SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT,
                                        SDL_LOGICAL_PRESENTATION_LETTERBOX))
    return false;
  Game game = game_start();
  if (!smoke) {
    (void)game_load_profile(&game, "yorunge_profil.dat");
    (void)game_load_sandbox_text(&game, WORKSHOP_TEXT);
    game.sandbox_notice = 0;
  }
  SDL_Gamepad *pads[8] = {0};
  int pad_count = 0;
  if (!smoke) {
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    for (int i = 0; ids && i < count && pad_count < 8; ++i) {
      SDL_Gamepad *gp = SDL_OpenGamepad(ids[i]);
      if (gp)
        pads[pad_count++] = gp;
    }
    SDL_free(ids);
  }
  Uint64 last = SDL_GetTicksNS();
  bool dirty = true, ok = true;
  double drag_start_x = 0.0, drag_start_y = 0.0;
  int frames = 0;
  while (true) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT ||
          (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)) {
        ok = !smoke;
        goto cleanup;
      }
      if (event.type == SDL_EVENT_KEY_DOWN)
        key(&game, event.key.key, event.key.repeat);
      else if (!smoke && event.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
               event.button.button == SDL_BUTTON_LEFT) {
        float lx = 0.0f, ly = 0.0f;
        SDL_RenderCoordinatesFromWindow(renderer, event.button.x,
                                        event.button.y, &lx, &ly);
        double px = (double)lx, py = (double)ly;
        if (game.menu) {
          int hit = menu_hit_mission(px, py);
          if (hit == LEVELS)
            start_endless(&game, 0);
          else if (hit == LEVELS + 1)
            start_daily(&game, 0);
          else if (hit == LEVELS + 2)
            start_sandbox(&game);
          else if (hit >= 0)
            select_mission(&game, hit);
        } else if (game.sandbox_mode && sandbox_hit_toolbar(px, py) >= 0) {
          (void)handle_sandbox_toolbar(&game, sandbox_hit_toolbar(px, py));
        } else if (launch_button_hit(px, py)) {
          launch(&game);
        } else if (game.sandbox_mode && game.sandbox_tool != SB_TOOL_AIM &&
                   px >= 82.0 && px <= 802.0 && py >= 124.0 && py <= 484.0) {
          (void)sandbox_apply_screen(&game, px, py);
        } else if (px >= 32.0 && px <= 844.0 && py >= 94.0 && py <= 542.0 &&
                   game.state != FLIGHT && game.state != COMPLETE) {
          game.dragging_aim = true;
          drag_start_x = px;
          drag_start_y = py;
          aim_from_screen(&game, px, py);
        }
      } else if (!smoke && event.type == SDL_EVENT_MOUSE_MOTION &&
                 game.dragging_aim) {
        float lx = 0.0f, ly = 0.0f;
        SDL_RenderCoordinatesFromWindow(renderer, event.motion.x,
                                        event.motion.y, &lx, &ly);
        aim_from_screen(&game, (double)lx, (double)ly);
      } else if (!smoke && event.type == SDL_EVENT_MOUSE_BUTTON_UP &&
                 event.button.button == SDL_BUTTON_LEFT && game.dragging_aim) {
        float lx = 0.0f, ly = 0.0f;
        game.dragging_aim = false;
        SDL_RenderCoordinatesFromWindow(renderer, event.button.x,
                                        event.button.y, &lx, &ly);
        aim_from_screen(&game, (double)lx, (double)ly);
        if (hypot((double)lx - drag_start_x, (double)ly - drag_start_y) >= 12.0)
          launch(&game);
      }
      if (event.type == SDL_EVENT_GAMEPAD_ADDED && pad_count < 8) {
        SDL_Gamepad *gp = SDL_OpenGamepad(event.gdevice.which);
        if (gp)
          pads[pad_count++] = gp;
      } else if (event.type == SDL_EVENT_GAMEPAD_REMOVED) {
        for (int i = 0; i < pad_count; ++i) {
          if (SDL_GetGamepadID(pads[i]) == event.gdevice.which) {
            SDL_CloseGamepad(pads[i]);
            pads[i] = pads[--pad_count];
            break;
          }
        }
      } else if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        gamepad_button(&game, event.gbutton.button);
      dirty = true;
    }
    if (!smoke && (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)) {
      SDL_Delay(80);
      continue;
    }
    Uint64 now = SDL_GetTicksNS();
    double dt = SDL_min((double)(now - last) * 1e-9, 0.05);
    last = now;
    if (smoke && frames == 1)
      launch(&game);
    if (smoke && game.state == FLIGHT) {
      advance(&game, frames == 1 ? 0.5 : 3);
      dirty = true;
    } else if (!smoke && tick_world(&game, dt)) {
      dirty = true;
    }
    if (!dirty) {
      SDL_Delay(16);
      continue;
    }
    dirty = false;
    if (!view_draw(renderer, texture, &game) || !SDL_RenderPresent(renderer)) {
      ok = false;
      goto cleanup;
    }
    if (smoke && ++frames == 3) {
      ok = true;
      goto cleanup;
    }
    SDL_Delay(16);
  }
cleanup:
  if (!smoke)
    (void)game_save_profile(&game, "yorunge_profil.dat");
  for (int i = 0; i < pad_count; ++i)
    SDL_CloseGamepad(pads[i]);
  return ok;
}

int main(int argc, char **argv) {
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
    SDL_Log("%s", SDL_GetError());
    return 1;
  }
  SDL_Window *window = SDL_CreateWindow(
      "Yörünge Lab", WIDTH, HEIGHT,
      SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
  SDL_Renderer *renderer = window ? SDL_CreateRenderer(window, "vulkan") : NULL;
  SDL_Texture *texture =
      renderer ? SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                   SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT)
               : NULL;
  const bool smoke = argc == 2 && SDL_strcmp(argv[1], "--smoke") == 0;
  const bool bench = argc == 2 && SDL_strcmp(argv[1], "--bench") == 0;
  bool ok = texture && (bench ? run_bench(renderer, texture)
                              : run(window, renderer, texture, smoke));
  if (!ok)
    SDL_Log("Hata: %s", SDL_GetError());
  if (texture)
    SDL_DestroyTexture(texture);
  if (renderer)
    SDL_DestroyRenderer(renderer);
  if (window)
    SDL_DestroyWindow(window);
  SDL_Quit();
  return ok ? 0 : 1;
}
