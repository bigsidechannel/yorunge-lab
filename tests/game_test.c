#include "game.h"
#include <stdio.h>
#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      fprintf(stderr, "%s\n", #expr);                                          \
      return 1;                                                                \
    }                                                                          \
  } while (0)
int main(void) {
  Game g = {0};
  game_apply(&g, NEXT);
  CHECK(g.level == 0);
  for (int i = 0; i < 20; i++) {
    game_apply(&g, LEFT);
    game_apply(&g, DOWN);
  }
  CHECK(g.player.x == -LIMIT_X && g.player.y == -LIMIT_Y);
  game_apply(&g, RESET);
  for (int i = 0; i < 5; i++) {
    CHECK(g.level == i && !g.player.x && !g.player.y);
    Point t = game_target(&g);
    for (int j = 0; j < LIMIT_X; j++) {
      if (g.player.x != t.x)
        game_apply(&g, t.x < 0 ? LEFT : RIGHT);
    }
    for (int j = 0; j < LIMIT_Y; j++) {
      if (g.player.y != t.y)
        game_apply(&g, t.y < 0 ? DOWN : UP);
    }
    CHECK(game_solved(&g));
    game_apply(&g, LEFT);
    CHECK(game_solved(&g));
    game_apply(&g, NEXT);
  }
  CHECK(g.level == 0);
}
