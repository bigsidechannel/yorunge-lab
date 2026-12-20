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
double tangent_angle(const Game *g, double x) {
  return atan(slope(g) + 2.0 * curvature(g) * x);
}
double range(const Game *g) { return -slope(g) / curvature(g); }
double stop_x(const Game *g) {
  const Mission *m = &missions[g->level];
  if (m->wall > 0 && range(g) > m->wall && altitude(g, m->wall) <= m->height)
    return m->wall;
  return range(g);
}
void toggle_menu(Game *g) {
  if (g->state == FLIGHT)
    return;
  g->menu = !g->menu;
}
void select_mission(Game *g, int level) {
  if (level < 0 || level >= LEVELS)
    return;
  int saved_filter = g->filter_speed;
  *g = game_start();
  g->level = level;
  g->filter_speed = saved_filter;
}
void reset_mission(Game *g) { select_mission(g, g->level); }
void set_speed_filter(Game *g, int speed) {
  if (speed == 0 || (speed >= 8 && speed <= 13))
    g->filter_speed = speed;
}
void cycle_speed_filter(Game *g) {
  if (g->filter_speed == 0)
    g->filter_speed = 8;
  else if (g->filter_speed >= 13)
    g->filter_speed = 0;
  else
    g->filter_speed++;
}
TrialStats trial_stats(const Game *g) {
  TrialStats s = {0};
  double sum = 0;
  for (int i = 0; i < g->count; i++) {
    Trial t = g->trials[i];
    if (g->filter_speed != 0 && t.speed != g->filter_speed)
      continue;
    s.count++;
    sum += t.error;
    if (t.result == HIT)
      s.hits++;
  }
  if (s.count > 0)
    s.mean_error = sum / s.count;
  return s;
}
void adjust(Game *g, int angle, int speed) {
  if (g->menu) {
    int delta = angle != 0 ? angle : -speed;
    if (delta != 0)
      g->level = (int)fmin(LEVELS - 1, fmax(0, g->level + (delta > 0 ? 1 : -1)));
    return;
  }
  if (g->state == FLIGHT || g->state == COMPLETE)
    return;
  g->angle = (int)fmin(70, fmax(20, g->angle + angle));
  g->speed = (int)fmin(13, fmax(8, g->speed + speed));
  g->state = AIM;
  g->x = 0;
}
void launch(Game *g) {
  if (g->menu) {
    select_mission(g, g->level);
    return;
  }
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
    select_mission(g, g->level + 1);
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
