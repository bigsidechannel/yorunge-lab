#include "game.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
const Mission missions[LEVELS] = {
    {"Ay ovası", "Lunar Plain", 8, .5, 0, 0},
    {"Kristal sırtı", "Crystal Ridge", 12, .45, 6, 3.5},
    {"Son geçit", "Final Gate", 15, .35, 8, 5}};
Game game_start(void) {
  Game g = {.angle = 35, .speed = 10};
  for (int i = 0; i < LEVELS; i++)
    g.best_error[i] = -1.0;
  return g;
}
static double radians(const Game *g) {
  return g->angle * 3.141592653589793 / 180;
}
double gravity_value(const Game *g) {
  if (g->gravity_mode == 1)
    return 3.71;
  if (g->gravity_mode == 2)
    return 1.62;
  return 10.0;
}
static double vx(const Game *g) {
  double v = g->speed * cos(radians(g)) + (double)g->wind_level;
  return v > 0.5 ? v : 0.5;
}
static double vy(const Game *g) { return g->speed * sin(radians(g)); }
double slope(const Game *g) { return vy(g) / vx(g); }
// y = ax² + bx, g = gravity_value(g)
double curvature(const Game *g) {
  double v = vx(g);
  return (-0.5 * gravity_value(g)) / (v * v);
}
double altitude(const Game *g, double x) {
  return x * (slope(g) + curvature(g) * x);
}
double tangent_angle(const Game *g, double x) {
  return atan(slope(g) + 2.0 * curvature(g) * x);
}
double range(const Game *g) { return -slope(g) / curvature(g); }
ParabolaAnalytics game_parabola_analytics(const Game *g) {
  double gv = gravity_value(g);
  double v_y = vy(g);
  double v_x = vx(g);
  double t_peak = v_y / gv;
  double y_peak = (v_y * v_y) / (2.0 * gv);
  return (ParabolaAnalytics){
      .t_peak = t_peak,
      .t_flight = 2.0 * t_peak,
      .x_peak = v_x * t_peak,
      .y_peak = y_peak,
      .range_x = range(g),
  };
}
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
static void keep_profile(Game *dst, const Game *src) {
  dst->filter_speed = src->filter_speed;
  dst->english = src->english;
  dst->color_mode = src->color_mode;
  for (int i = 0; i < LEVELS; i++) {
    dst->cleared[i] = src->cleared[i];
    dst->best_error[i] = src->best_error[i];
  }
}
void select_mission(Game *g, int level) {
  if (level < 0 || level >= LEVELS)
    return;
  Game prev = *g;
  *g = game_start();
  keep_profile(g, &prev);
  g->level = level;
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
void toggle_language(Game *g) { g->english = !g->english; }
void toggle_color_mode(Game *g) { g->color_mode = (g->color_mode + 1) % 2; }
void cycle_gravity(Game *g) {
  if (g->state == FLIGHT)
    return;
  g->gravity_mode = (g->gravity_mode + 1) % 3;
  g->state = AIM;
  g->x = 0;
}
void cycle_wind(Game *g) {
  if (g->state == FLIGHT)
    return;
  if (g->wind_level == 0)
    g->wind_level = 1;
  else if (g->wind_level == 1)
    g->wind_level = -1;
  else
    g->wind_level = 0;
  g->state = AIM;
  g->x = 0;
}
bool replay_last_shot(Game *g) {
  if (!g || g->state == FLIGHT || g->count <= 0)
    return false;
  Trial last = g->trials[g->count - 1];
  g->menu = false;
  g->angle = last.angle;
  g->speed = last.speed;
  g->state = FLIGHT;
  g->x = 0;
  return true;
}
bool game_export_csv(const Game *g, const char *path) {
  if (!g || !path || path[0] == '\0')
    return false;
  FILE *f = fopen(path, "wb");
  if (!f)
    return false;
  if (fprintf(f, "shot,angle_deg,speed_mps,gravity_mps2,wind_mps,error_m,result\n") <= 0) {
    fclose(f);
    return false;
  }
  const double grav = gravity_value(g);
  for (int i = 0; i < g->count; i++) {
    Trial t = g->trials[i];
    const char *res = t.result == HIT       ? "HIT"
                      : t.result == BLOCKED ? "BLOCKED"
                                            : "MISS";
    if (fprintf(f, "%d,%d,%d,%.2f,%d,%.4f,%s\n", i + 1, t.angle, t.speed, grav,
                g->wind_level, t.error, res) <= 0) {
      fclose(f);
      return false;
    }
  }
  return fclose(f) == 0;
}
static uint32_t profile_hash(const char *buf) {
  uint32_t h = 2166136261u;
  for (size_t i = 0; buf[i] != '\0'; i++) {
    h ^= (uint8_t)buf[i];
    h *= 16777619u;
  }
  return h;
}
bool game_save_profile(const Game *g, const char *path) {
  if (!g || !path || path[0] == '\0')
    return false;
  char payload[256];
  int n = snprintf(payload, sizeof payload,
                   "YL1 %d %d %d %d %.4f %d %.4f %d %.4f", g->english ? 1 : 0,
                   g->color_mode, g->filter_speed, g->cleared[0] ? 1 : 0,
                   g->best_error[0], g->cleared[1] ? 1 : 0, g->best_error[1],
                   g->cleared[2] ? 1 : 0, g->best_error[2]);
  if (n <= 0 || (size_t)n >= sizeof payload)
    return false;
  FILE *f = fopen(path, "wb");
  if (!f)
    return false;
  int w = fprintf(f, "%s %08x\n", payload, profile_hash(payload));
  bool ok = w > 0 && fclose(f) == 0;
  return ok;
}
bool game_load_profile(Game *g, const char *path) {
  if (!g || !path || path[0] == '\0')
    return false;
  FILE *f = fopen(path, "rb");
  if (!f)
    return false;
  char line[320];
  bool read_ok = fgets(line, sizeof line, f) != NULL;
  fclose(f);
  if (!read_ok)
    return false;
  int en = 0, cm = 0, fs = 0, c0 = 0, c1 = 0, c2 = 0;
  double b0 = -1, b1 = -1, b2 = -1;
  unsigned hash = 0;
  if (sscanf(line, "YL1 %d %d %d %d %lf %d %lf %d %lf %x", &en, &cm, &fs, &c0,
             &b0, &c1, &b1, &c2, &b2, &hash) != 10)
    return false;
  char check[256];
  snprintf(check, sizeof check, "YL1 %d %d %d %d %.4f %d %.4f %d %.4f", en, cm,
           fs, c0, b0, c1, b1, c2, b2);
  if (profile_hash(check) != hash)
    return false;
  g->english = en != 0;
  g->color_mode = (cm == 1) ? 1 : 0;
  set_speed_filter(g, fs);
  g->cleared[0] = c0 != 0;
  g->cleared[1] = c1 != 0;
  g->cleared[2] = c2 != 0;
  g->best_error[0] = b0;
  g->best_error[1] = b1;
  g->best_error[2] = b2;
  return true;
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
    Game prev = *g;
    *g = game_start();
    keep_profile(g, &prev);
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
  if (g->state == HIT) {
    g->cleared[g->level] = true;
    if (g->best_error[g->level] < 0.0 || error < g->best_error[g->level])
      g->best_error[g->level] = error;
  }
  if (g->count == HISTORY) {
    memmove(g->trials, g->trials + 1, (HISTORY - 1) * sizeof(Trial));
    g->count--;
  }
  g->trials[g->count++] = (Trial){g->angle, g->speed, error, g->state};
}
