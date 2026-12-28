#include "controls/controls.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      printf("line %d: %s\n", __LINE__, #expr);                                \
      exit(1);                                                                 \
    }                                                                          \
  } while (0)
#define MS UINT64_C(1000000)

static void press(Controls *c, SDL_Keycode key, bool repeat, uint64_t time) {
  CHECK(controls_key(c, key, repeat, time) == MT_SUCCESS);
}

static void compare(const Game *a, const Game *b) {
  CHECK(a->level == b->level && a->state == b->state && a->count == b->count);
  CHECK(a->speed == b->speed && a->angle == b->angle &&
        fabs(a->x - b->x) < 1e-9);
  for (int i = 0; i < a->count; ++i) {
    const Trial *x = &a->trials[i], *y = &b->trials[i];
    CHECK(x->speed == y->speed && x->angle == y->angle &&
          x->result == y->result);
    CHECK(fabs(x->error - y->error) < 1e-9);
  }
}

// Her bir olay dizisini aynı anda başlat. Olayları ancak kare zamanı gelince
// ilet.
static void replay(unsigned frame_ms) {
  Controls c;
  CHECK(controls_init(&c, 0) == MT_SUCCESS);
  Game g = game_start(), reference = game_start();
  // Önce 13 ıskalama, ardından üç isabet ve ikinci görevde bir çarpışma.
  // Sıfır girdilerinde ayar yapmadan yalnız fırlatma tuşuna basılır.
  const struct {
    int angle, speed;
  } sequence[] = {{35, 10}, {36, 10}, {37, 10}, {38, 10}, {39, 10},
                  {40, 10}, {41, 10}, {42, 10}, {43, 10}, {44, 10},
                  {45, 10}, {46, 10}, {47, 10}, {27, 10}, {0, 0},
                  {0, 0},   {51, 11}, {0, 0},   {58, 13}, {0, 0},
                  {55, 12}, {0, 0},   {48, 12}, {0, 0},   {34, 8},  {0, 0},
                  {64, 9},  {0, 0}};
  for (unsigned round = 0; round < sizeof(sequence) / sizeof(*sequence);
       ++round) {
    const uint64_t base = (uint64_t)round * 4000 * MS;
    int diff = 0, boost = 0;
    if (sequence[round].angle) {
      diff = sequence[round].angle - reference.angle;
      boost = sequence[round].speed - reference.speed;
      adjust(&reference, diff, boost);
    }
    launch(&reference);
    advance(&reference, 4);
    uint64_t now = base;
    while (now < base + 4000 * MS) {
      uint64_t end = now + frame_ms * MS;
      if (end > base + 4000 * MS)
        end = base + 4000 * MS;
      if (now < base + 11 * MS && end >= base + 11 * MS) {
        for (int i = 0; i < abs(diff); ++i)
          press(&c, diff < 0 ? SDLK_LEFT : SDLK_RIGHT, i != 0, base + 11 * MS);
        for (int i = 0; i < abs(boost); ++i)
          press(&c, boost < 0 ? SDLK_DOWN : SDLK_UP, i != 0, base + 11 * MS);
      }
      if (now < base + 23 * MS && end >= base + 23 * MS)
        press(&c, round % 2 ? SDLK_RETURN : SDLK_SPACE, false, base + 23 * MS);
      if (now < base + 2500 * MS && end >= base + 2500 * MS)
        press(&c, round % 2 ? SDLK_RETURN : SDLK_SPACE, true, base + 2500 * MS);
      controls_frame(&c, &g, end, false);
      now = end;
    }
    compare(&g, &reference);
    if (round == 12)
      CHECK(g.count == HISTORY && g.trials[0].angle == 36);
    if (round == 15)
      CHECK(g.state == BLOCKED && g.x == 6);
  }
  CHECK(g.level == 7 && g.cleared[6]);
  controls_shutdown(&c);
}

int main(void) {
  replay(4);
  replay(17);
  replay(33);
  replay(50);
  Controls c;
  CHECK(controls_init(&c, 0) == MT_SUCCESS);
  Game g = game_start();
  press(&c, SDLK_DOWN, false, MS);
  press(&c, SDLK_SPACE, false, 2 * MS);
  press(&c, SDLK_RIGHT, true, 3 * MS);
  CHECK(!controls_frame(&c, &g, 9 * MS, false));
  CHECK(g.state == AIM);
  CHECK(controls_frame(&c, &g, 10 * MS, false));
  CHECK(g.speed == 9 && g.angle == 35 && g.state == FLIGHT);
  double x = g.x;
  CHECK(!controls_frame(&c, &g, 20 * MS, true));
  CHECK(!controls_frame(&c, &g, 5000 * MS, false));
  CHECK(g.x == x);
  CHECK(controls_frame(&c, &g, 6000 * MS, false));
  CHECK(fabs(g.x - 6 * x) < 1e-9);
  controls_shutdown(&c);
  CHECK(controls_init(&c, 0) == MT_SUCCESS);
  g = game_start();
  for (int cycle = 0; cycle < 2; ++cycle) {
    uint64_t boundary = (uint64_t)(cycle + 1) * 10 * MS;
    for (unsigned i = 0; i < MT_INPUT_EVENTS / 2; ++i)
      press(&c, i % 2 ? SDLK_RIGHT : SDLK_LEFT, true, boundary);
    CHECK(controls_key(&c, SDLK_RETURN, false, boundary) ==
          MT_ERROR_OUT_OF_MEMORY);
    CHECK(controls_frame(&c, &g, boundary, false));
    CHECK(!c.count && g.angle == 35 && g.state == AIM);
  }
  controls_shutdown(&c);

  // Kumanda yolu: bağlanma, yön + fırlatma, yerçekimi/rüzgar ve ayrılma.
  CHECK(controls_init(&c, 0) == MT_SUCCESS);
  g = game_start();
  CHECK(controls_gamepad_connect(&c, 1) == MT_SUCCESS);
  CHECK(controls_gamepad(&c, 1, MT_PAD_DPAD_RIGHT, MS) == MT_SUCCESS);
  CHECK(controls_gamepad(&c, 1, MT_PAD_DPAD_UP, 2 * MS) == MT_SUCCESS);
  CHECK(controls_gamepad(&c, 1, MT_PAD_LEFT_SHOULDER, 3 * MS) == MT_SUCCESS);
  CHECK(controls_gamepad(&c, 1, MT_PAD_RIGHT_SHOULDER, 4 * MS) == MT_SUCCESS);
  CHECK(controls_gamepad(&c, 1, MT_PAD_BACK, 5 * MS) == MT_SUCCESS);
  CHECK(controls_gamepad(&c, 1, MT_PAD_SOUTH, 6 * MS) == MT_SUCCESS);
  CHECK(controls_frame(&c, &g, 10 * MS, false));
  CHECK(g.angle == 36 && g.speed == 11 && g.gravity_mode == 1 &&
        g.wind_level == 1 && g.show_guide && g.state == FLIGHT);
  CHECK(controls_gamepad_disconnect(&c, 1, 20 * MS) == MT_SUCCESS);
  CHECK(!mt_input_gamepad_connected(c.input, 1));
  // Sonsuz mod ve 8. gorev tuslari
  CHECK(controls_key(&c, SDLK_8, false, 30 * MS) == MT_SUCCESS);
  CHECK(controls_frame(&c, &g, 40 * MS, false) && g.level == 7 && !g.endless_mode);
  CHECK(controls_key(&c, SDLK_N, false, 50 * MS) == MT_SUCCESS);
  CHECK(controls_frame(&c, &g, 60 * MS, false) && g.endless_mode);
  CHECK(controls_key(&c, SDLK_D, false, 70 * MS) == MT_SUCCESS);
  CHECK(controls_frame(&c, &g, 80 * MS, false) && g.daily_mode);
  controls_shutdown(&c);

  // MtReplayLog deterministik diske kayit ve geri oynatma dogrulamasi
  CHECK(controls_init(&c, 0) == MT_SUCCESS);
  g = game_start();
  press(&c, SDLK_RIGHT, false, 10 * MS);
  press(&c, SDLK_RIGHT, true, 12 * MS);
  press(&c, SDLK_SPACE, false, 20 * MS);
  for (uint64_t t_ms = 50; t_ms <= 3000; t_ms += 50)
    controls_frame(&c, &g, t_ms * MS, false);
  const char *rep_path = "yorunge_test_replay.mtrep";
  CHECK(controls_save_replay(&c, rep_path));
  Game replayed = {0};
  size_t ev_count = 0;
  CHECK(controls_replay_file(rep_path, &replayed, &ev_count));
  CHECK(ev_count == 3 && replayed.angle == g.angle &&
        replayed.speed == g.speed && replayed.state == g.state &&
        fabs(replayed.x - g.x) < 1e-9);
  remove(rep_path);
  controls_shutdown(&c);
  return 0;
}
