#include "controls/controls.h"
#include "display/display.h"
#include <stdio.h>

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

static bool run(Display *d, Controls *controls, bool smoke) {
  Game game = game_start();
  int frames = 0;
  bool redraw = true, retry = false;
  const uint64_t start = mt_time_ns();
  for (;;) {
    if (smoke && mt_time_ns() - start > UINT64_C(15000000000))
      return false;
    SDL_Event event;
    // mathot 0.5.0 pencere alıcısı ok tekrarlarını süzer. Tek olay
    // kuyruğunu doğrudan okuyarak SDL tekrar zamanlarını koru.
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT ||
          event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
          (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE))
        return !smoke;
      if (!smoke && event.type == SDL_EVENT_KEY_DOWN &&
          controls_key(controls, event.key.key, event.key.repeat,
                       event.key.timestamp) != MT_SUCCESS)
        return false;
      if (display_event(d, &event))
        retry = true;
    }
    bool minimized = mt_window_minimized(d->window);
    if (!smoke)
      redraw |= controls_frame(controls, &game, mt_time_ns(), minimized);
    if (minimized) {
      mt_delay_ms(80);
      continue;
    }
    if (redraw) {
      if (smoke && !smoke_step(controls, &game, frames))
        return false;
      if (display_update(d, &game) != MT_SUCCESS)
        return false;
      redraw = false;
      retry = true;
    }
    if (retry) {
      if (display_present(d, &retry, NULL) != MT_SUCCESS)
        return false;
      if (smoke && !retry) {
        if (++frames == 3)
          return true;
        redraw = true;
      }
    }
    mt_delay_ms(16);
  }
}

int main(int argc, char **argv) {
  if (argc == 2 && SDL_strcmp(argv[1], "--engine-version") == 0) {
    printf("mathot %s\n", mt_version());
    return 0;
  }
  SDL_Log("mathot %s", mt_version());
  Display display = {0};
  Controls controls = {0};
  bool ok = display_open(&display) == MT_SUCCESS &&
            controls_init(&controls, mt_time_ns()) == MT_SUCCESS &&
            run(&display, &controls,
                argc == 2 && SDL_strcmp(argv[1], "--smoke") == 0);
  if (!ok)
    SDL_Log("Oyun döngüsü tamamlanamadı");
  mt_input_destroy(controls.input);
  display_close(&display);
  return ok ? 0 : 1;
}
