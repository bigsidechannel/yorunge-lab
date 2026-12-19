#include "game.h"
static const Point targets[] = {{3, 2}, {-4, 3}, {-2, -4}, {6, -3}, {0, 4}};
enum { COUNT = sizeof targets / sizeof targets[0] };

Point game_target(const Game *game) { return targets[game->level]; }
bool game_solved(const Game *game) {
  Point goal = game_target(game);
  return game->player.x == goal.x && game->player.y == goal.y;
}
void game_apply(Game *game, Action action) {
  if (action == RESET) {
    game->player = (Point){0};
    return;
  }
  if (game_solved(game)) {
    if (action == NEXT)
      *game = (Game){.level = (game->level + 1) % COUNT};
    return;
  }
  Point *p = &game->player;
  switch (action) {
  case LEFT:
    if (p->x > -LIMIT_X)
      p->x--;
    break;
  case RIGHT:
    if (p->x < LIMIT_X)
      p->x++;
    break;
  case DOWN:
    if (p->y > -LIMIT_Y)
      p->y--;
    break;
  case UP:
    if (p->y < LIMIT_Y)
      p->y++;
    break;
  default:
    break;
  }
}
