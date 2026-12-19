#ifndef GAME_H
#define GAME_H
enum { LIMIT_X = 6, LIMIT_Y = 4 };
typedef struct {
  int x, y;
} Point;
typedef struct {
  Point player;
  int level;
} Game;
typedef enum { LEFT, RIGHT, UP, DOWN, RESET, NEXT } Action;
Point game_target(const Game *game);
bool game_solved(const Game *game);
void game_apply(Game *game, Action action);
#endif
