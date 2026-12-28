#include "display/display.h"
#include <stdlib.h>

#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      SDL_Log("Satır %d: %s", __LINE__, #expr);                                \
      return false;                                                            \
    }                                                                          \
  } while (0)

static void events(Display *d) {
  SDL_Event event;
  while (SDL_PollEvent(&event))
    display_event(d, &event);
}

static bool capture(Display *d, MtImage *image, unsigned width,
                    unsigned height) {
  for (int i = 0; i < 120; ++i) {
    events(d);
    mt_image_free(image);
    bool retry;
    CHECK(display_present(d, &retry, image) == MT_SUCCESS);
    if (!retry && image->width == width && image->height == height)
      return image->rgba && mt_renderer_stats(d->renderer).draw_calls == 1;
    mt_delay_ms(10);
  }
  SDL_Log("Beklenen %ux%u, gelen %ux%u", width, height, image->width,
          image->height);
  return false;
}

static bool original(Display *d, MtImage *image, Game *game) {
  static uint32_t source[WIDTH * HEIGHT];
  static uint8_t expected[WIDTH * HEIGHT * 4];
  CHECK(view_paint(source, WIDTH * 4, game));
  CHECK(SDL_ConvertPixels(WIDTH, HEIGHT, SDL_PIXELFORMAT_ARGB8888, source,
                          WIDTH * 4, SDL_PIXELFORMAT_RGBA32, expected,
                          WIDTH * 4));
  CHECK(display_update(d, game) == MT_SUCCESS);
  CHECK(capture(d, image, WIDTH, HEIGHT));
  for (size_t i = 0; i < sizeof expected; ++i) {
    if (abs(image->rgba[i] - expected[i]) > 1) {
      SDL_Log("Bayt %zu, beklenen %u, gelen %u", i, (unsigned)expected[i],
              (unsigned)image->rgba[i]);
      return false;
    }
  }
  return true;
}

static bool color_at(const MtImage *image, unsigned x, unsigned y, int r, int g,
                     int b) {
  const uint8_t *p = image->rgba + 4 * (image->width * y + x);
  return abs(p[0] - r) <= 1 && abs(p[1] - g) <= 1 && abs(p[2] - b) <= 1 &&
         p[3] == 255;
}

static bool minimized(Display *d, bool value) {
  CHECK(mt_window_minimize(d->window, value) == MT_SUCCESS);
  for (int i = 0; i < 200; ++i) {
    events(d);
    if (mt_window_minimized(d->window) == value)
      return true;
    mt_delay_ms(10);
  }
  return false;
}

static bool exercise(Display *d, MtImage *image) {
  CHECK(display_open(d) == MT_SUCCESS);
  Game game = game_start();
  CHECK(original(d, image, &game));
  launch(&game);
  advance(&game, 0.5);
  CHECK(game.state == FLIGHT && original(d, image, &game));
  advance(&game, 3);
  CHECK(game.count == 1 && original(d, image, &game));
  CHECK(mt_window_resize(d->window, 1000, 380) == MT_SUCCESS);
  CHECK(capture(d, image, 1000, 380));
  CHECK(color_at(image, 650, 230, 96, 239, 198));
  CHECK(color_at(image, 805, 230, 9, 15, 30));
  CHECK(minimized(d, true));
  mt_image_free(image);
  bool retry;
  CHECK(display_present(d, &retry, image) == MT_SUCCESS && retry &&
        !image->rgba);
  CHECK(minimized(d, false));
  CHECK(capture(d, image, 1000, 380));
  CHECK(color_at(image, 650, 230, 96, 239, 198));
  CHECK(mt_window_resize(d->window, 600, 700) == MT_SUCCESS);
  CHECK(capture(d, image, 600, 700));
  CHECK(color_at(image, 450, 390, 96, 239, 198));
  CHECK(color_at(image, 450, 150, 9, 15, 30));
  // GPU parçacık + kamera sarsıntı katmanını doğrula.
  CHECK(mt_window_resize(d->window, WIDTH, HEIGHT) == MT_SUCCESS);
  Game fx_game = game_start();
  select_mission(&fx_game, 3);
  adjust(&fx_game, 55 - fx_game.angle, 12 - fx_game.speed);
  launch(&fx_game);
  CHECK(display_fx_step(d, &fx_game, AIM, 0, 0, false, UINT64_C(16000000)));
  CHECK(mt_particles2_stats(d->particles).alive > 0 &&
        mt_particles2_stats(d->thrust_particles).alive > 0 &&
        d->cam_rig.trauma > 0.0f);
  advance(&fx_game, 10.0);
  CHECK(fx_game.state == HIT && fx_game.star_collected);
  CHECK(display_fx_step(d, &fx_game, FLIGHT, 0, 0, false, UINT64_C(16000000)));
  // Sekme vadisi + Çekim sapanı GPU efektleri
  select_mission(&fx_game, 6);
  adjust(&fx_game, 64 - fx_game.angle, 9 - fx_game.speed);
  launch(&fx_game);
  advance(&fx_game, 10.0);
  CHECK(fx_game.bounces == 1 && fx_game.state == HIT);
  CHECK(display_fx_step(d, &fx_game, FLIGHT, 0, 0, false, UINT64_C(16000000)));
  select_mission(&fx_game, 8);
  adjust(&fx_game, 42 - fx_game.angle, 10 - fx_game.speed);
  launch(&fx_game);
  advance(&fx_game, 10.0);
  CHECK(fx_game.in_well && fx_game.state == HIT);
  CHECK(display_fx_step(d, &fx_game, FLIGHT, 0, 0, false, UINT64_C(16000000)));
  CHECK(display_update(d, &fx_game) == MT_SUCCESS);
  mt_image_free(image);
  bool fx_retry = false;
  CHECK(display_present(d, &fx_retry, image) == MT_SUCCESS);
  return true;
}

int main(void) {
  Display d = {0};
  MtImage image = {0};
  bool ok = exercise(&d, &image);
  mt_image_free(&image);
  display_close(&d);
  return ok ? 0 : 1;
}
