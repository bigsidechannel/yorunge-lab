/** @file benchmark.c
 * @brief İki sunum yolunda aynı zaman çizelgesini oynatıp süreleri kaydeder.
 */
#include "view.h"
#include <inttypes.h>
#include <stdio.h>
#ifdef YORUNGE_MATHOT
#include "controls/controls.h"
#include "display/display.h"
#else
typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *texture;
} Display;

static bool open_sdl(Display *d) {
  if (!SDL_Init(SDL_INIT_VIDEO))
    return false;
  d->window = SDL_CreateWindow("Yörünge Lab", WIDTH, HEIGHT,
                               SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE |
                                   SDL_WINDOW_HIGH_PIXEL_DENSITY);
  if (!d->window)
    return false;
  d->renderer = SDL_CreateRenderer(d->window, "vulkan");
  if (!d->renderer ||
      !SDL_SetRenderLogicalPresentation(d->renderer, WIDTH, HEIGHT,
                                        SDL_LOGICAL_PRESENTATION_LETTERBOX))
    return false;
  d->texture = SDL_CreateTexture(d->renderer, SDL_PIXELFORMAT_ARGB8888,
                                 SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
  bool matched = SDL_getenv("YORUNGE_BENCH_VSYNC") != NULL;
  if (matched && !SDL_SetRenderVSync(d->renderer, 1))
    return false;
  int sync;
  if (!d->texture || !SDL_GetRenderVSync(d->renderer, &sync) ||
      sync != (matched ? 1 : 0))
    return false;
  fprintf(stderr, "SDL vsync=%d\n", sync);
  return true;
}
#endif

enum { STEPS = 100, ROUNDS = 5 };
typedef struct {
  State state;
  int count;
  double x;
  uint64_t update, present;
} Sample;

static bool draw_frame(Display *d, const Game *game, Sample *sample) {
  uint64_t start = SDL_GetTicksNS();
#ifdef YORUNGE_MATHOT
  if (display_update(d, game) != MT_SUCCESS)
    return false;
  uint64_t middle = SDL_GetTicksNS();
  bool retry;
  if (display_present(d, &retry, NULL) != MT_SUCCESS || retry)
    return false;
  uint64_t end = SDL_GetTicksNS();
  if (d->width != WIDTH || d->height != HEIGHT)
    return false;
#else
  if (!view_draw(d->renderer, d->texture, game))
    return false;
  uint64_t middle = SDL_GetTicksNS();
  if (!SDL_RenderPresent(d->renderer))
    return false;
  uint64_t end = SDL_GetTicksNS();
  int w, h;
  if (!SDL_GetRenderOutputSize(d->renderer, &w, &h) || w != WIDTH ||
      h != HEIGHT)
    return false;
#endif
  sample->update = middle - start;
  sample->present = end - middle;
  return true;
}

static bool replay(Display *d, Sample *samples) {
  Game game = game_start();
#ifdef YORUNGE_MATHOT
  Controls controls = {0};
  if (controls_init(&controls, 0) != MT_SUCCESS)
    return false;
#endif
  bool ok = true;
  for (int i = 0; i < STEPS; ++i) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT ||
          event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
          event.type == SDL_EVENT_WINDOW_MINIMIZED)
        ok = false;
    }
    if (!ok)
      break;
#ifdef YORUNGE_MATHOT
    if (i == 10 && controls_key(&controls, SDLK_SPACE, false,
                                controls.last_ns) != MT_SUCCESS) {
      ok = false;
      break;
    }
    bool dirty =
        controls_frame(&controls, &game, controls.last_ns + 20000000, false);
#else
    if (i == 10)
      launch(&game);
    bool dirty = game.state == FLIGHT;
    if (dirty)
      advance(&game, 0.020);
#endif
    samples[i] =
        (Sample){.state = game.state, .count = game.count, .x = game.x};
    if ((i == 0 || dirty) && !draw_frame(d, &game, &samples[i])) {
      ok = false;
      break;
    }
  }
#ifdef YORUNGE_MATHOT
  mt_input_destroy(controls.input);
#endif
  return ok && game.count == 1 && game.state == MISS;
}

int main(void) {
  Display d = {0};
  Sample samples[ROUNDS][STEPS];
#ifdef YORUNGE_MATHOT
  bool ok = display_open(&d) == MT_SUCCESS;
#else
  bool ok = open_sdl(&d);
#endif
  const SDL_DisplayMode *mode =
      ok ? SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay()) : NULL;
  if (mode)
    fprintf(stderr, "%s %.2f Hz\n", SDL_GetCurrentVideoDriver(),
            (double)mode->refresh_rate);
  for (int r = 0; ok && r < ROUNDS; ++r)
    ok = replay(&d, samples[r]);
  if (!ok)
    fprintf(stderr, "Ölçüm tamamlanamadı: %s\n", SDL_GetError());
#ifdef YORUNGE_MATHOT
  display_close(&d);
#else
  SDL_DestroyTexture(d.texture);
  SDL_DestroyRenderer(d.renderer);
  SDL_DestroyWindow(d.window);
  SDL_Quit();
#endif
  if (!ok)
    return 1;
  // Isınma turunu çıkar. Disk ve terminal çıktısı ölçümün dışında kalır.
  puts("round,step,state,count,x,update_ns,present_ns");
  for (int r = 1; r < ROUNDS; ++r)
    for (int i = 0; i < STEPS; ++i) {
      Sample s = samples[r][i];
      printf("%d,%d,%d,%d,%.17g,%" PRIu64 ",%" PRIu64 "\n", r, i, (int)s.state,
             s.count, s.x, s.update, s.present);
    }
  return 0;
}
