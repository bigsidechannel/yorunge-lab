#include "game.h"
#include <math.h>
#include <stdio.h>
#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      fprintf(stderr, "line %d: %s\n", __LINE__, #expr);                       \
      return 1;                                                                \
    }                                                                          \
  } while (0)
int main(void) {
  Game g = game_start();
  adjust(&g, 10, 0);
  CHECK(fabs(range(&g) - 10) < 1e-9 && fabs(altitude(&g, 5) - 2.5) < 1e-9);
  launch(&g);
  advance(&g, .1);
  adjust(&g, 1, 1);
  CHECK(g.state == FLIGHT && g.angle == 45 && g.speed == 10);
  advance(&g, 10);
  CHECK(g.state == MISS && g.count == 1);
  for (int i = 0; i < 15; i++) {
    launch(&g);
    advance(&g, 10);
  }
  CHECK(g.count == HISTORY);
  adjust(&g, -99, 99);
  CHECK(g.angle == 20 && g.speed == 13);
  for (int i = 0; i < LEVELS; i++) {
    CHECK(g.level == i);
    if (i == 1) {
      launch(&g);
      advance(&g, 10);
      CHECK(g.state == BLOCKED && g.x == 6);
    }
    for (int speed = 8; speed <= 13 && g.state != HIT; speed++) {
      for (int a = 20; a <= 70 && g.state != HIT; a++) {
        adjust(&g, a - g.angle, speed - g.speed);
        launch(&g);
        advance(&g, 10);
      }
    }
    CHECK(g.state == HIT &&
          fabs(g.x - missions[i].target) <= missions[i].radius);
    launch(&g);
  }
  CHECK(g.state == COMPLETE);
  launch(&g);
  CHECK(g.state == AIM && !g.level && !g.count);
}
