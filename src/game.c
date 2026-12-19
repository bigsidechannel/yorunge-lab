#include "game.h"
#include <math.h>
#include <string.h>
const Mission missions[LEVELS] = {{"Ay ovası", 8, .5, 0, 0},
                                  {"Kristal sırtı", 12, .45, 6, 3.5},
                                  {"Son geçit", 15, .35, 8, 5}};
Game game_start(void) { return (Game){.angle = 35, .speed = 10}; }
static double radians(const Game *g) {
  return g->angle * 3.141592653589793 / 180;
}
static double vx(const Game *g) { return g->speed * cos(radians(g)); }
double slope(const Game *g) { return tan(radians(g)); }
// y = ax² + bx, g = 10 m/s²
double curvature(const Game *g) {
  double v = vx(g);
  return -5 / (v * v);
}
double altitude(const Game *g, double x) {
  return x * (slope(g) + curvature(g) * x);
}
double range(const Game *g) { return -slope(g) / curvature(g); }
double stop_x(const Game *g) {
  const Mission *m = &missions[g->level];
  if (m->wall > 0 && range(g) > m->wall && altitude(g, m->wall) <= m->height)
    return m->wall;
  return range(g);
}
void adjust(Game *g, int angle, int speed) {
  if (g->state == FLIGHT || g->state == COMPLETE)
    return;
  g->angle = (int)fmin(70, fmax(20, g->angle + angle));
  g->speed = (int)fmin(13, fmax(8, g->speed + speed));
  g->state = AIM;
  g->x = 0;
}
void launch(Game *g) {
  if (g->state == FLIGHT)
    return;
  if (g->state == COMPLETE) {
    *g = game_start();
    return;
  }
  if (g->state == HIT) {
    if (g->level == LEVELS - 1) {
      g->state = COMPLETE;
      return;
    }
    int n = g->level + 1;
    *g = game_start();
    g->level = n;
    return;
  }
  g->state = FLIGHT;
  g->x = 0;
}
void advance(Game *g, double seconds) {
  if (g->state != FLIGHT)
    return;
  g->x += vx(g) * seconds;
  double end = stop_x(g);
  if (g->x < end)
    return;
  g->x = end;
  const Mission *m = &missions[g->level];
  double error = fabs(end - m->target);
  g->state = end < range(g) ? BLOCKED : error <= m->radius ? HIT : MISS;
  if (g->count == HISTORY) {
    memmove(g->trials, g->trials + 1, (HISTORY - 1) * sizeof(Trial));
    g->count--;
  }
  g->trials[g->count++] = (Trial){g->angle, g->speed, error, g->state};
}
