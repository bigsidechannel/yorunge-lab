#include "game.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static const double BOUNCE_RESTITUTION = 0.90;

const Mission missions[LEVELS] = {
    {"Ay ovası", "Lunar Plain", 8.0, 0.50, 0.0, 0.0, 0.0, 0.0, 0.0, 4.0, 2.3, 0,
     0, 0.0, 0.0, 0.0},
    {"Kristal sırtı", "Crystal Ridge", 12.0, 0.45, 6.0, 3.5, 0.0, 0.0, 0.0, 6.0,
     5.6, 0, 0, 0.0, 0.0, 0.0},
    {"Son geçit", "Final Gate", 15.0, 0.35, 8.0, 5.0, 0.0, 0.0, 0.0, 8.0, 6.2,
     0, 0, 0.0, 0.0, 0.0},
    {"İkiz kanyon", "Twin Canyon", 13.5, 0.40, 5.0, 2.6, 9.5, 2.0, 4.6, 9.5,
     4.0, 0, 0, 0.0, 0.0, 0.0},
    {"Rüzgar koridoru", "Wind Corridor", 12.5, 0.40, 6.5, 3.2, 0.0, 0.0, 0.0,
     6.5, 4.0, 0, -1, 0.0, 0.0, 0.0},
    {"Mars yörüngesi", "Mars Orbit", 16.0, 0.38, 0.0, 0.0, 8.5, 2.0, 4.2, 8.5,
     2.7, 1, 0, 0.0, 0.0, 0.0},
    {"Sekme vadisi", "Ricochet Valley", 12.2, 0.45, 9.5, 2.2, 0.0, 0.0, 0.0,
     9.5, 3.6, 0, 0, 6.4, 0.85, 0.0},
    {"Hareketli istasyon", "Moving Station", 12.0, 0.48, 6.0, 3.2, 0.0, 0.0,
     0.0, 6.0, 4.4, 0, 0, 0.0, 0.0, 1.5},
};

const Mission *active_mission(const Game *g) {
  return g->endless_mode ? &g->endless_mission : &missions[g->level];
}

double current_target(const Game *g) {
  const Mission *m = active_mission(g);
  if (m->target_amp <= 0.0)
    return m->target;
  return m->target + m->target_amp * sin(g->env_time * 1.1);
}

Game game_start(void) {
  Game g = {.angle = 35,
            .speed = 10,
            .gravity_mode = missions[0].default_gravity,
            .wind_level = missions[0].default_wind,
            .bounce_scale = 1.0,
            .endless_seed = UINT64_C(0x594f52554e474531)};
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

static double seg_altitude(const Game *g, double x, double x0, double vy_scale) {
  double dx = x - x0;
  double s = (vy(g) * vy_scale) / vx(g);
  double c = curvature(g);
  double y = dx * (s + c * dx);
  return y < 0.0 ? 0.0 : y;
}

double capsule_altitude(const Game *g, double x) {
  if (g->bounces > 0 && x >= g->bounce_x)
    return seg_altitude(g, x, g->bounce_x, g->bounce_scale);
  return altitude(g, x);
}

double capsule_tangent(const Game *g, double x) {
  if (g->bounces > 0 && x >= g->bounce_x) {
    double dx = x - g->bounce_x;
    double s = (vy(g) * g->bounce_scale) / vx(g);
    return atan(s + 2.0 * curvature(g) * dx);
  }
  return tangent_angle(g, x);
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

static double segment_stop(const Game *g, double x0, double vy_scale,
                           bool *out_blocked) {
  const Mission *m = active_mission(g);
  double s = (vy(g) * vy_scale) / vx(g);
  double c = curvature(g);
  double end = x0 + (-s / c);
  bool blocked = false;
  if (m->wall > x0 && end > m->wall &&
      seg_altitude(g, m->wall, x0, vy_scale) <= m->height) {
    end = m->wall;
    blocked = true;
  }
  if (m->gate_x > x0 && end > m->gate_x) {
    double gy = seg_altitude(g, m->gate_x, x0, vy_scale);
    if (gy <= m->gate_lo || gy >= m->gate_hi) {
      end = m->gate_x;
      blocked = true;
    }
  }
  if (out_blocked)
    *out_blocked = blocked;
  return end;
}

double stop_x(const Game *g) { return segment_stop(g, 0.0, 1.0, NULL); }

void predict_trajectory(const Game *g, double *out_end, double *out_bounce_x,
                        bool *out_blocked) {
  const Mission *m = active_mission(g);
  bool blocked1 = false;
  double end1 = segment_stop(g, 0.0, 1.0, &blocked1);
  double bx = 0.0;
  double final_end = end1;
  bool final_blocked = blocked1;
  if (!blocked1 && m->pad_x > 0.0 && fabs(end1 - m->pad_x) <= m->pad_r) {
    bx = end1;
    final_end = segment_stop(g, bx, BOUNCE_RESTITUTION, &final_blocked);
  }
  if (out_end)
    *out_end = final_end;
  if (out_bounce_x)
    *out_bounce_x = bx;
  if (out_blocked)
    *out_blocked = final_blocked;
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
  dst->best_streak = src->best_streak;
  dst->endless_seed = src->endless_seed;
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
  g->endless_mode = false;
  g->gravity_mode = missions[level].default_gravity;
  g->wind_level = missions[level].default_wind;
}

static uint64_t next_u64(uint64_t *state) {
  uint64_t z = (*state += UINT64_C(0x9e3779b97f4a7c15));
  z = (z ^ (z >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
  z = (z ^ (z >> 27)) * UINT64_C(0x94d049bb133111eb);
  return z ^ (z >> 31);
}

static void generate_endless_mission(Game *g) {
  uint64_t *st = &g->endless_seed;
  if (*st == 0)
    *st = UINT64_C(0x594f52554e474531);
  // Çözülebilir bir gizli açı ve hız seçip coğrafyayı onun etrafında kur.
  int sol_angle = 32 + (int)(next_u64(st) % 31u); // [32..62]
  int sol_speed = 9 + (int)(next_u64(st) % 5u);   // [9..13]
  int grav_mode = (next_u64(st) % 4u == 0u) ? 1 : 0;
  int wind = grav_mode == 0 ? ((int)(next_u64(st) % 3u) - 1) : 0;
  if (grav_mode == 1) {
    sol_speed = 8;
    sol_angle = 26 + (int)(next_u64(st) % 14u); // [26..39]
  }
  Game probe = *g;
  probe.angle = sol_angle;
  probe.speed = sol_speed;
  probe.gravity_mode = grav_mode;
  probe.wind_level = wind;
  double r = range(&probe);
  if (r < 7.0 || r > 16.2) {
    grav_mode = 0;
    wind = 0;
    sol_angle = 45;
    sol_speed = 11;
    probe.gravity_mode = 0;
    probe.wind_level = 0;
    probe.angle = sol_angle;
    probe.speed = sol_speed;
    r = range(&probe);
  }
  double mid_x = floor(r * 0.5 * 2.0) * 0.5;
  double mid_y = altitude(&probe, mid_x);
  bool use_gate = (next_u64(st) & 1u) != 0 && mid_y >= 2.2 && mid_y <= 6.2;
  Mission m = {
      .name = "Sonsuz Görev",
      .name_en = "Endless Mission",
      .target = round(r * 10.0) / 10.0,
      .radius = 0.48,
      .wall = use_gate ? 0.0 : mid_x,
      .height = use_gate ? 0.0 : fmax(1.0, floor((mid_y - 0.9) * 10.0) / 10.0),
      .gate_x = use_gate ? mid_x : 0.0,
      .gate_lo = use_gate ? fmax(0.8, mid_y - 1.1) : 0.0,
      .gate_hi = use_gate ? fmin(7.8, mid_y + 1.1) : 0.0,
      .star_x = mid_x,
      .star_y = fmin(7.5, mid_y),
      .default_gravity = grav_mode,
      .default_wind = wind,
      .pad_x = 0.0,
      .pad_r = 0.0,
      .target_amp = (g->endless_streak >= 2 && r >= 9.0 && r <= 14.5) ? 1.1 : 0.0,
  };
  g->endless_mission = m;
  g->gravity_mode = m.default_gravity;
  g->wind_level = m.default_wind;
}

bool start_endless(Game *g, uint64_t seed) {
  if (!g)
    return false;
  Game prev = *g;
  int streak = prev.endless_mode ? prev.endless_streak : 0;
  *g = game_start();
  keep_profile(g, &prev);
  g->endless_mode = true;
  g->endless_streak = streak;
  if (seed != 0)
    g->endless_seed = seed;
  generate_endless_mission(g);
  return true;
}

void reset_mission(Game *g) {
  if (g->endless_mode) {
    Mission kept = g->endless_mission;
    int streak = g->endless_streak;
    Game prev = *g;
    *g = game_start();
    keep_profile(g, &prev);
    g->endless_mode = true;
    g->endless_mission = kept;
    g->endless_streak = streak;
    g->gravity_mode = kept.default_gravity;
    g->wind_level = kept.default_wind;
    return;
  }
  select_mission(g, g->level);
}

bool aim_from_screen(Game *g, double px, double py) {
  if (!g || g->menu || g->state == FLIGHT || g->state == COMPLETE)
    return false;
  // Fırlatma rampası (82, 484). Sürükleme vektörünü açı ve hıza çevir.
  double dx = px - 82.0;
  double dy = 484.0 - py;
  if (dx < 8.0)
    dx = 8.0;
  if (dy < 4.0)
    dy = 4.0;
  double deg = atan2(dy, dx) * 180.0 / 3.141592653589793;
  int angle = (int)lround(fmin(70.0, fmax(20.0, deg)));
  double dist = hypot(dx, dy);
  // 80 px -> 8 m/s, 360 px -> 13 m/s
  double t = fmin(1.0, fmax(0.0, (dist - 80.0) / 280.0));
  int speed = 8 + (int)lround(t * 5.0);
  bool changed = (angle != g->angle || speed != g->speed || g->state != AIM);
  g->angle = angle;
  g->speed = speed;
  g->state = AIM;
  g->x = 0.0;
  g->bounces = 0;
  g->bounce_x = 0.0;
  g->bounce_scale = 1.0;
  g->star_collected = false;
  g->drag_px = px;
  g->drag_py = py;
  return changed;
}

int menu_hit_mission(double px, double py) {
  // Sonsuz mod düğmesi: üst sağ (760, 118, 368, 42)
  if (px >= 760.0 && px <= 1128.0 && py >= 118.0 && py <= 160.0)
    return LEVELS;
  // 2 sütun x 4 satır kart düzeni
  for (int i = 0; i < LEVELS; i++) {
    int col = i % 2;
    int row = i / 2;
    double x = 72.0 + col * 540.0;
    double y = 196.0 + row * 126.0;
    if (px >= x && px <= x + 516.0 && py >= y && py <= y + 112.0)
      return i;
  }
  return -1;
}

bool launch_button_hit(double px, double py) {
  return px >= 890.0 && px <= 1142.0 && py >= 451.0 && py <= 509.0;
}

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
  g->bounces = 0;
  g->bounce_x = 0;
  g->bounce_scale = 1.0;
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
  g->bounces = 0;
  g->bounce_x = 0;
  g->bounce_scale = 1.0;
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
  g->bounces = 0;
  g->bounce_x = 0;
  g->bounce_scale = 1.0;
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
  char payload[640];
  int n = snprintf(payload, sizeof payload, "YL3 %d %d %d %d %d %d",
                   g->english ? 1 : 0, g->color_mode, g->filter_speed,
                   g->show_guide ? 1 : 0, g->total_score, g->best_streak);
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
  char line[720];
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

  int expected_levels = 0;
  int en = 0, cm = 0, fs = 0, sg = 0, score = 0, streak = 0, consumed = 0;
  if (strncmp(line, "YL2 ", 4) == 0) {
    expected_levels = 6;
    if (sscanf(line, "YL2 %d %d %d %d %d%n", &en, &cm, &fs, &sg, &score,
               &consumed) != 5 ||
        score < 0)
      return false;
  } else if (strncmp(line, "YL3 ", 4) == 0) {
    expected_levels = LEVELS;
    if (sscanf(line, "YL3 %d %d %d %d %d %d%n", &en, &cm, &fs, &sg, &score,
               &streak, &consumed) != 6 ||
        score < 0 || streak < 0)
      return false;
  } else {
    return false;
  }
  bool cl[LEVELS] = {0};
  int st[LEVELS] = {0};
  double be[LEVELS];
  for (int i = 0; i < LEVELS; i++)
    be[i] = -1.0;
  const char *p = line + consumed;
  for (int i = 0; i < expected_levels; i++) {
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
  g->best_streak = streak;
  for (int i = 0; i < expected_levels; i++) {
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
  g->bounces = 0;
  g->bounce_x = 0;
  g->bounce_scale = 1.0;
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
    if (g->endless_mode) {
      start_endless(g, 0);
      return;
    }
    if (g->level == LEVELS - 1) {
      g->state = COMPLETE;
      return;
    }
    select_mission(g, g->level + 1);
    return;
  }
  g->state = FLIGHT;
  g->x = 0;
  g->bounces = 0;
  g->bounce_x = 0;
  g->bounce_scale = 1.0;
  g->star_collected = false;
  g->last_shot_score = 0;
}

static bool passed_star_seg(const Game *g, double prev_x, double next_x,
                            double x0, double vy_scale) {
  const Mission *m = active_mission(g);
  if (m->star_x <= 0.0 || g->star_collected)
    return false;
  double lo = fmax(prev_x, m->star_x - 0.65);
  double hi = fmin(next_x, m->star_x + 0.65);
  if (hi < lo)
    return false;
  const int samples = 12;
  for (int i = 0; i <= samples; i++) {
    double sx = lo + (hi - lo) * ((double)i / (double)samples);
    double sy = seg_altitude(g, sx, x0, vy_scale);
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
  const Mission *m = active_mission(g);
  if (m->target_amp > 0.0)
    g->env_time += seconds;
  double prev_x = g->x;
  double next_x = g->x + vx(g) * seconds;

  double final_end = 0.0, bx = 0.0;
  bool final_blocked = false;
  predict_trajectory(g, &final_end, &bx, &final_blocked);

  // İlk yaydan ikinci yaya geçiş (zıplama platformu)
  if (g->bounces == 0 && bx > 0.0 && next_x >= bx) {
    if (passed_star_seg(g, prev_x, bx, 0.0, 1.0))
      g->star_collected = true;
    g->bounces = 1;
    g->bounce_x = bx;
    g->bounce_scale = BOUNCE_RESTITUTION;
    prev_x = bx;
  }

  double clamped = next_x < final_end ? next_x : final_end;
  if (g->bounces > 0) {
    if (passed_star_seg(g, prev_x, clamped, g->bounce_x, g->bounce_scale))
      g->star_collected = true;
  } else {
    if (passed_star_seg(g, prev_x, clamped, 0.0, 1.0))
      g->star_collected = true;
  }

  if (next_x < final_end) {
    g->x = next_x;
    return;
  }
  g->x = final_end;
  double tgt = current_target(g);
  double error = fabs(final_end - tgt);
  g->state = final_blocked ? BLOCKED : error <= m->radius ? HIT : MISS;
  if (g->state == HIT) {
    const bool precise = error <= m->radius * 0.40;
    const int stars = 1 + (precise ? 1 : 0) + (g->star_collected ? 1 : 0);
    const int prec_bonus =
        (int)lround((1.0 - fmin(1.0, error / fmax(0.01, m->radius))) * 100.0);
    const int shot_score = 100 + prec_bonus + (g->star_collected ? 150 : 0) +
                           (g->bounces > 0 ? 75 : 0) +
                           (g->count == 0 ? 50 : 0);
    g->last_shot_score = shot_score;
    g->total_score += shot_score;
    if (g->endless_mode) {
      g->endless_streak++;
      if (g->endless_streak > g->best_streak)
        g->best_streak = g->endless_streak;
    } else {
      g->cleared[g->level] = true;
      if (stars > g->best_stars[g->level])
        g->best_stars[g->level] = stars;
      if (g->best_error[g->level] < 0.0 || error < g->best_error[g->level])
        g->best_error[g->level] = error;
    }
  } else if (g->endless_mode) {
    g->endless_streak = 0;
  }
  if (g->count == HISTORY) {
    memmove(g->trials, g->trials + 1, (HISTORY - 1) * sizeof(Trial));
    g->count--;
  }
  g->trials[g->count++] = (Trial){g->angle, g->speed, error, g->state};
}

bool tick_world(Game *g, double seconds) {
  if (!g || g->menu)
    return false;
  if (g->state == FLIGHT) {
    advance(g, seconds);
    return true;
  }
  const Mission *m = active_mission(g);
  if (m->target_amp > 0.0 && g->state != COMPLETE) {
    g->env_time += seconds;
    return true;
  }
  return false;
}
