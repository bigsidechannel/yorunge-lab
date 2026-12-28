#include "game.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

const Mission missions[LEVELS] = {
    {"Ay ovası", "Lunar Plain", 8.0, 0.50, 0.0, 0.0, 0.0, 0.0, 0.0, 4.0, 2.3, 0,
     0},
    {"Kristal sırtı", "Crystal Ridge", 12.0, 0.45, 6.0, 3.5, 0.0, 0.0, 0.0, 6.0,
     5.6, 0, 0},
    {"Son geçit", "Final Gate", 15.0, 0.35, 8.0, 5.0, 0.0, 0.0, 0.0, 8.0, 6.2,
     0, 0},
    {"İkiz kanyon", "Twin Canyon", 13.5, 0.40, 5.0, 2.6, 9.5, 2.0, 4.6, 9.5,
     4.0, 0, 0},
    {"Rüzgar koridoru", "Wind Corridor", 12.5, 0.40, 6.5, 3.2, 0.0, 0.0, 0.0,
     6.5, 4.0, 0, -1},
    {"Mars yörüngesi", "Mars Orbit", 16.0, 0.38, 0.0, 0.0, 8.5, 2.0, 4.2, 8.5,
     2.7, 1, 0},
};

Game game_start(void) {
  Game g = {.angle = 35,
            .speed = 10,
            .gravity_mode = missions[0].default_gravity,
            .wind_level = missions[0].default_wind};
  for (int i = 0; i < LEVELS; i++)
    g.best_error[i] = -1.0;
  return g;
}

static double radians(const Game *g) {
  return g->angle * 3.141592653589793 / 180.0;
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
  double end = range(g);
  if (m->wall > 0.0 && end > m->wall && altitude(g, m->wall) <= m->height)
    end = m->wall;
  if (m->gate_x > 0.0 && end > m->gate_x) {
    double gy = altitude(g, m->gate_x);
    if (gy <= m->gate_lo || gy >= m->gate_hi)
      end = m->gate_x;
  }
  return end;
}

void toggle_menu(Game *g) {
  if (g->state == FLIGHT)
    return;
  g->menu = !g->menu;
}

void toggle_guide(Game *g) { g->show_guide = !g->show_guide; }

static void keep_profile(Game *dst, const Game *src) {
  dst->filter_speed = src->filter_speed;
  dst->english = src->english;
  dst->color_mode = src->color_mode;
  dst->show_guide = src->show_guide;
  dst->total_score = src->total_score;
  for (int i = 0; i < LEVELS; i++) {
    dst->cleared[i] = src->cleared[i];
    dst->best_stars[i] = src->best_stars[i];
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
  g->gravity_mode = missions[level].default_gravity;
  g->wind_level = missions[level].default_wind;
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
  g->star_collected = false;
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
  g->star_collected = false;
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
  g->star_collected = false;
  return true;
}

bool game_export_csv(const Game *g, const char *path) {
  if (!g || !path || path[0] == '\0')
    return false;
  FILE *f = fopen(path, "wb");
  if (!f)
    return false;
  if (fprintf(f, "shot,angle_deg,speed_mps,gravity_mps2,wind_mps,error_m,result\n") <=
      0) {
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
  char payload[512];
  int n = snprintf(payload, sizeof payload, "YL2 %d %d %d %d %d",
                   g->english ? 1 : 0, g->color_mode, g->filter_speed,
                   g->show_guide ? 1 : 0, g->total_score);
  if (n <= 0 || (size_t)n >= sizeof payload)
    return false;
  for (int i = 0; i < LEVELS; i++) {
    int add = snprintf(payload + n, sizeof payload - (size_t)n, " %d %d %.4f",
                       g->cleared[i] ? 1 : 0, g->best_stars[i],
                       g->best_error[i]);
    if (add <= 0 || (size_t)(n + add) >= sizeof payload)
      return false;
    n += add;
  }
  uint32_t sum = profile_hash(payload);
  FILE *f = fopen(path, "wb");
  if (!f)
    return false;
  int w = fprintf(f, "%s %08x\n", payload, sum);
  return fclose(f) == 0 && w > 0;
}

bool game_load_profile(Game *g, const char *path) {
  if (!g || !path || path[0] == '\0')
    return false;
  FILE *f = fopen(path, "rb");
  if (!f)
    return false;
  char line[600];
  bool got = fgets(line, sizeof line, f) != NULL;
  fclose(f);
  if (!got)
    return false;
  size_t len = strlen(line);
  while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
    line[--len] = '\0';
  char *last_sp = strrchr(line, ' ');
  if (!last_sp)
    return false;
  unsigned int stored_sum = 0;
  if (sscanf(last_sp + 1, "%8x", &stored_sum) != 1 || strlen(last_sp + 1) != 8)
    return false;
  *last_sp = '\0';
  if (profile_hash(line) != stored_sum)
    return false;

  if (strncmp(line, "YL1 ", 4) == 0) {
    int en = 0, cm = 0, fs = 0, c0 = 0, c1 = 0, c2 = 0;
    double e0 = -1, e1 = -1, e2 = -1;
    if (sscanf(line, "YL1 %d %d %d %d %lf %d %lf %d %lf", &en, &cm, &fs, &c0,
               &e0, &c1, &e1, &c2, &e2) != 9)
      return false;
    g->english = en != 0;
    g->color_mode = (cm == 1) ? 1 : 0;
    set_speed_filter(g, fs);
    g->cleared[0] = c0 != 0;
    g->cleared[1] = c1 != 0;
    g->cleared[2] = c2 != 0;
    g->best_error[0] = e0;
    g->best_error[1] = e1;
    g->best_error[2] = e2;
    return true;
  }

  if (strncmp(line, "YL2 ", 4) != 0)
    return false;
  int en = 0, cm = 0, fs = 0, sg = 0, score = 0, consumed = 0;
  if (sscanf(line, "YL2 %d %d %d %d %d%n", &en, &cm, &fs, &sg, &score,
             &consumed) != 5 ||
      score < 0)
    return false;
  bool cl[LEVELS] = {0};
  int st[LEVELS] = {0};
  double be[LEVELS];
  const char *p = line + consumed;
  for (int i = 0; i < LEVELS; i++) {
    int c_val = 0, s_val = 0, step = 0;
    double e_val = -1.0;
    if (sscanf(p, " %d %d %lf%n", &c_val, &s_val, &e_val, &step) != 3 ||
        s_val < 0 || s_val > 3)
      return false;
    cl[i] = c_val != 0;
    st[i] = s_val;
    be[i] = e_val;
    p += step;
  }
  if (*p != '\0')
    return false;
  g->english = en != 0;
  g->color_mode = (cm == 1) ? 1 : 0;
  set_speed_filter(g, fs);
  g->show_guide = sg != 0;
  g->total_score = score;
  for (int i = 0; i < LEVELS; i++) {
    g->cleared[i] = cl[i];
    g->best_stars[i] = st[i];
    g->best_error[i] = be[i];
  }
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
  g->star_collected = false;
}

void launch(Game *g) {
  if (g->menu) {
    select_mission(g, g->level);
    return;
  }
  if (g->state == FLIGHT)
    return;
  if (g->state == COMPLETE) {
    select_mission(g, 0);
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
  g->star_collected = false;
  g->last_shot_score = 0;
}

static bool passed_star(const Game *g, double prev_x, double next_x) {
  const Mission *m = &missions[g->level];
  if (m->star_x <= 0.0 || g->star_collected)
    return false;
  if (next_x < m->star_x - 0.65 || prev_x > m->star_x + 0.65)
    return false;
  // Parabol üzerinde yıldız penceresiyle kesişen aralıkta adım boyutundan bağımsız örnekle.
  double lo = fmax(prev_x, m->star_x - 0.65);
  double hi = fmin(next_x, m->star_x + 0.65);
  if (hi < lo)
    return false;
  const int samples = 12;
  for (int i = 0; i <= samples; i++) {
    double sx = lo + (hi - lo) * ((double)i / (double)samples);
    double sy = altitude(g, sx);
    double dx = sx - m->star_x;
    double dy = sy - m->star_y;
    if (dx * dx + dy * dy <= 0.65 * 0.65)
      return true;
  }
  return false;
}

void advance(Game *g, double seconds) {
  if (g->state != FLIGHT)
    return;
  double prev_x = g->x;
  g->x += vx(g) * seconds;
  double end = stop_x(g);
  double clamped = g->x < end ? g->x : end;
  if (passed_star(g, prev_x, clamped))
    g->star_collected = true;
  if (g->x < end)
    return;
  g->x = end;
  const Mission *m = &missions[g->level];
  double error = fabs(end - m->target);
  g->state = end < range(g) ? BLOCKED : error <= m->radius ? HIT : MISS;
  if (g->state == HIT) {
    const bool precise = error <= m->radius * 0.40;
    const int stars = 1 + (precise ? 1 : 0) + (g->star_collected ? 1 : 0);
    const int prec_bonus =
        (int)lround((1.0 - fmin(1.0, error / fmax(0.01, m->radius))) * 100.0);
    const int shot_score = 100 + prec_bonus + (g->star_collected ? 150 : 0) +
                           (g->count == 0 ? 50 : 0);
    g->last_shot_score = shot_score;
    g->total_score += shot_score;
    g->cleared[g->level] = true;
    if (stars > g->best_stars[g->level])
      g->best_stars[g->level] = stars;
    if (g->best_error[g->level] < 0.0 || error < g->best_error[g->level])
      g->best_error[g->level] = error;
  }
  if (g->count == HISTORY) {
    memmove(g->trials, g->trials + 1, (HISTORY - 1) * sizeof(Trial));
    g->count--;
  }
  g->trials[g->count++] = (Trial){g->angle, g->speed, error, g->state};
}
