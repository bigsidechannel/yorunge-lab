#include "game.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static const double BOUNCE_RESTITUTION = 0.90;
static const double RK2_DT = 0.005;

const Mission missions[LEVELS] = {
    {"Ay ovası", "Lunar Plain", 8.0, 0.50, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1,
     {4.0, 0, 0}, {2.3, 0, 0}, 0, 0, 0.0, 0.0, 0.0, 0, 0, 0, 0},
    {"Kristal sırtı", "Crystal Ridge", 12.0, 0.45, 6.0, 3.5, 0.0, 0.0, 0.0, 0.0,
     1, {6.0, 0, 0}, {5.6, 0, 0}, 0, 0, 0.0, 0.0, 0.0, 0, 0, 0, 0},
    {"Son geçit", "Final Gate", 15.0, 0.35, 8.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1,
     {8.0, 0, 0}, {6.2, 0, 0}, 0, 0, 0.0, 0.0, 0.0, 0, 0, 0, 0},
    {"İkiz kanyon", "Twin Canyon", 13.5, 0.40, 5.0, 2.6, 9.5, 2.0, 4.6, 0.0, 1,
     {9.5, 0, 0}, {4.0, 0, 0}, 0, 0, 0.0, 0.0, 0.0, 0, 0, 0, 0},
    {"Rüzgar koridoru", "Wind Corridor", 12.5, 0.40, 6.5, 3.2, 0.0, 0.0, 0.0,
     0.0, 1, {6.5, 0, 0}, {4.0, 0, 0}, 0, -1, 0.0, 0.0, 0.0, 0, 0, 0, 0},
    {"Mars yörüngesi", "Mars Orbit", 16.0, 0.38, 0.0, 0.0, 8.5, 2.0, 4.2, 0.0,
     1, {8.5, 0, 0}, {2.7, 0, 0}, 1, 0, 0.0, 0.0, 0.0, 0, 0, 0, 0},
    {"Sekme vadisi", "Ricochet Valley", 12.2, 0.45, 9.5, 2.2, 0.0, 0.0, 0.0,
     0.0, 1, {9.5, 0, 0}, {3.6, 0, 0}, 0, 0, 6.4, 0.85, 0.0, 0, 0, 0, 0},
    {"Hareketli istasyon", "Moving Station", 12.0, 0.48, 6.0, 3.2, 0.0, 0.0,
     0.0, 0.0, 1, {6.0, 0, 0}, {4.4, 0, 0}, 0, 0, 0.0, 0.0, 1.5, 0, 0, 0, 0},
    {"Çekim sapanı", "Gravity Slingshot", 13.0, 0.45, 5.5, 2.2, 0.0, 0.0, 0.0,
     0.0, 2, {4.0, 8.6, 0}, {2.2, 2.0, 0}, 0, 0, 0.0, 0.0, 0.0, 8.0, 4.8, 45.0,
     0.65},
    {"İtici çekirdek", "Repulsor Core", 15.0, 0.45, 10.5, 3.8, 0.0, 0.0, 0.0,
     0.0, 2, {5.9, 9.0, 0}, {4.0, 4.0, 0}, 0, 0, 0.0, 0.0, 0.0, 7.5, 2.4,
     -40.0, 0.60},
    {"Asansör geçit", "Elevator Gate", 13.5, 0.42, 4.5, 2.0, 8.0, 2.4, 4.8,
     1.0, 2, {4.4, 9.1, 0}, {4.3, 4.2, 0}, 0, 0, 0.0, 0.0, 0.0, 0, 0, 0, 0},
    {"Yörünge ustası", "Orbital Master", 14.5, 0.48, 0.0, 0.0, 0.0, 0.0, 0.0,
     0.0, 3, {3.4, 7.0, 10.8}, {1.2, 0.4, 1.2}, 0, 0, 6.0, 0.90, 0.9, 10.5, 4.2,
     38.0, 0.60},
};

static Mission default_sandbox_mission(void) {
  return (Mission){.name = "Özel Görev",
                   .name_en = "Custom Mission",
                   .target = 13.5,
                   .radius = 0.50,
                   .wall = 5.4,
                   .height = 1.9,
                   .star_count = 2,
                   .star_x = {4.2, 9.2, 0.0},
                   .star_y = {2.3, 2.5, 0.0},
                   .well_x = 8.4,
                   .well_y = 4.6,
                   .well_mu = 12.0,
                   .well_radius = 0.65};
}

const Mission *active_mission(const Game *g) {
  if (g->sandbox_mode)
    return &g->sandbox_mission;
  return (g->endless_mode || g->daily_mode) ? &g->custom_mission
                                            : &missions[g->level];
}

double current_target(const Game *g) {
  const Mission *m = active_mission(g);
  if (m->target_amp <= 0.0)
    return m->target;
  return m->target + m->target_amp * sin(g->env_time * 1.1);
}

void current_gate_window(const Game *g, double *out_lo, double *out_hi) {
  const Mission *m = active_mission(g);
  double off = m->gate_amp > 0.0 ? m->gate_amp * sin(g->env_time * 1.3) : 0.0;
  if (out_lo)
    *out_lo = m->gate_lo + off;
  if (out_hi)
    *out_hi = m->gate_hi + off;
}

static bool uses_numerical_sim(const Mission *m) {
  return m->well_mu != 0.0 || m->gate_amp > 0.0;
}

Game game_start(void) {
  Game g = {.angle = 35,
            .speed = 10,
            .gravity_mode = missions[0].default_gravity,
            .wind_level = missions[0].default_wind,
            .bounce_scale = 1.0,
            .endless_seed = UINT64_C(0x594f52554e474531),
            .sandbox_tool = SB_TOOL_AIM,
            .sandbox_mission = default_sandbox_mission(),
            .target_light = 1.0};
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
  const Mission *m = active_mission(g);
  if (uses_numerical_sim(m) && g->trail_count > 0 && fabs(x - g->x) < 1e-6)
    return g->y;
  if (g->bounces > 0 && x >= g->bounce_x)
    return seg_altitude(g, x, g->bounce_x, g->bounce_scale);
  return altitude(g, x);
}

double capsule_tangent(const Game *g, double x) {
  const Mission *m = active_mission(g);
  if (uses_numerical_sim(m) && g->state == FLIGHT &&
      (fabs(g->vx_cur) > 1e-6 || fabs(g->vy_cur) > 1e-6))
    return atan2(g->vy_cur, g->vx_cur);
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

static void well_accel(const Mission *m, double grav, double px, double py,
                       double *out_ax, double *out_ay) {
  double ax = 0.0, ay = -grav;
  if (m->well_mu != 0.0) {
    double dx = m->well_x - px;
    double dy = m->well_y - py;
    double r2 = dx * dx + dy * dy + 0.85 * 0.85;
    double inv = m->well_mu / (r2 * sqrt(r2));
    ax += dx * inv;
    ay += dy * inv;
  }
  *out_ax = ax;
  *out_ay = ay;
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
    double glo = 0.0, ghi = 0.0;
    current_gate_window(g, &glo, &ghi);
    double gy = seg_altitude(g, m->gate_x, x0, vy_scale);
    if (gy <= glo || gy >= ghi) {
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

int predict_curve(const Game *g, double *out_x, double *out_y, int cap,
                  double *out_end_x, bool *out_blocked) {
  if (!g || !out_x || !out_y || cap < 2)
    return 0;
  const Mission *m = active_mission(g);
  if (!uses_numerical_sim(m)) {
    double end = 0.0, bx = 0.0;
    bool blocked = false;
    predict_trajectory(g, &end, &bx, &blocked);
    Game pr = *g;
    if (bx > 0.0) {
      pr.bounces = 1;
      pr.bounce_x = bx;
      pr.bounce_scale = BOUNCE_RESTITUTION;
    } else {
      pr.bounces = 0;
    }
    double max_x = g->show_guide ? end : fmin(end, range(g) * 0.38);
    int count = cap < 120 ? cap : 120;
    for (int i = 0; i < count; ++i) {
      double px = max_x * (double)i / (double)(count - 1);
      out_x[i] = px;
      double py = capsule_altitude(&pr, px);
      out_y[i] = py < 0.0 ? 0.0 : py;
    }
    if (out_end_x)
      *out_end_x = end;
    if (out_blocked)
      *out_blocked = blocked;
    return count;
  }

  // Çekim kuyusu veya hareketli kapı için RK2 öngörü eğrisi.
  double grav = gravity_value(g);
  double x = 0.0, y = 0.0, vx_c = vx(g), vy_c = vy(g);
  double sim_t = g->env_time;
  int bounces = 0;
  bool blocked = false;
  int n = 0;
  out_x[n] = 0.0;
  out_y[n] = 0.0;
  ++n;
  int max_steps = g->show_guide ? 1600 : 180;
  for (int step = 0; step < max_steps; ++step) {
    double ax1, ay1, ax2, ay2;
    well_accel(m, grav, x, y, &ax1, &ay1);
    double mx = x + vx_c * 0.5 * RK2_DT;
    double my = y + vy_c * 0.5 * RK2_DT;
    double mvx = vx_c + ax1 * 0.5 * RK2_DT;
    double mvy = vy_c + ay1 * 0.5 * RK2_DT;
    well_accel(m, grav, mx, my, &ax2, &ay2);
    double nx = x + mvx * RK2_DT;
    double ny = y + mvy * RK2_DT;
    double nvx = vx_c + ax2 * RK2_DT;
    double nvy = vy_c + ay2 * RK2_DT;
    sim_t += RK2_DT;

    if (m->well_mu != 0.0 && m->well_radius > 0.0) {
      double dx = nx - m->well_x, dy = ny - m->well_y;
      if (dx * dx + dy * dy <= m->well_radius * m->well_radius) {
        x = nx;
        y = ny;
        blocked = true;
        break;
      }
    }
    if (m->wall > 0.0 && x < m->wall && nx >= m->wall) {
      double f = (m->wall - x) / (nx - x);
      double wy = y + f * (ny - y);
      if (wy <= m->height) {
        x = m->wall;
        y = wy;
        blocked = true;
        break;
      }
    }
    if (m->gate_x > 0.0 && x < m->gate_x && nx >= m->gate_x) {
      double f = (m->gate_x - x) / (nx - x);
      double gy = y + f * (ny - y);
      double off = m->gate_amp > 0.0 ? m->gate_amp * sin(sim_t * 1.3) : 0.0;
      if (gy <= m->gate_lo + off || gy >= m->gate_hi + off) {
        x = m->gate_x;
        y = gy;
        blocked = true;
        break;
      }
    }
    if (nx < -0.5 || nx > 18.5 || ny > 12.0) {
      x = nx;
      y = ny < 0.0 ? 0.0 : ny;
      break;
    }
    if (step > 2 && ny <= 0.0) {
      double f = (y - ny) > 1e-12 ? y / (y - ny) : 0.0;
      double lx = x + f * (nx - x);
      if (bounces == 0 && m->pad_x > 0.0 && fabs(lx - m->pad_x) <= m->pad_r) {
        x = lx;
        y = 0.01;
        vx_c = nvx;
        vy_c = fabs(nvy) * BOUNCE_RESTITUTION;
        bounces = 1;
        if (n < cap) {
          out_x[n] = x;
          out_y[n] = 0.0;
          ++n;
        }
        continue;
      }
      x = lx;
      y = 0.0;
      break;
    }
    x = nx;
    y = ny;
    vx_c = nvx;
    vy_c = nvy;
    if ((step % 8 == 0) && n < cap - 1) {
      out_x[n] = x;
      out_y[n] = y;
      ++n;
    }
  }
  if (n < cap) {
    out_x[n] = x;
    out_y[n] = y < 0.0 ? 0.0 : y;
    ++n;
  }
  if (out_end_x)
    *out_end_x = x;
  if (out_blocked)
    *out_blocked = blocked;
  return n;
}

static void reset_shot_state(Game *g) {
  g->state = AIM;
  g->x = 0.0;
  g->y = 0.0;
  g->vx_cur = 0.0;
  g->vy_cur = 0.0;
  g->flight_time = 0.0;
  g->sub_accum = 0.0;
  g->trail_count = 0;
  g->bounces = 0;
  g->bounce_x = 0.0;
  g->bounce_scale = 1.0;
  g->star_collected = false;
  g->stars_collected = 0;
  for (int i = 0; i < MAX_STARS; ++i)
    g->stars_got[i] = false;
  g->in_well = false;
  g->last_shot_score = 0;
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
  dst->daily_date = src->daily_date;
  dst->daily_cleared = src->daily_cleared;
  dst->daily_best_score = src->daily_best_score;
  for (int i = 0; i < LEVELS; i++) {
    dst->cleared[i] = src->cleared[i];
    dst->best_stars[i] = src->best_stars[i];
    dst->best_error[i] = src->best_error[i];
  }
  dst->sandbox_mission = src->sandbox_mission;
  dst->sandbox_tool = src->sandbox_tool;
  dst->sandbox_well_repel = src->sandbox_well_repel;
  dst->sandbox_dirty = src->sandbox_dirty;
}

void select_mission(Game *g, int level) {
  if (level < 0 || level >= LEVELS)
    return;
  Game prev = *g;
  *g = game_start();
  keep_profile(g, &prev);
  g->level = level;
  g->endless_mode = false;
  g->daily_mode = false;
  g->sandbox_mode = false;
  g->gravity_mode = missions[level].default_gravity;
  g->wind_level = missions[level].default_wind;
}

static uint64_t next_u64(uint64_t *state) {
  uint64_t z = (*state += UINT64_C(0x9e3779b97f4a7c15));
  z = (z ^ (z >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
  z = (z ^ (z >> 27)) * UINT64_C(0x94d049bb133111eb);
  return z ^ (z >> 31);
}

static void generate_procedural_mission(Game *g, uint64_t *st, const char *tr_n,
                                        const char *en_n, bool allow_moving) {
  if (*st == 0)
    *st = UINT64_C(0x594f52554e474531);
  int sol_angle = 32 + (int)(next_u64(st) % 31u);
  int sol_speed = 9 + (int)(next_u64(st) % 5u);
  int grav_mode = (next_u64(st) % 4u == 0u) ? 1 : 0;
  int wind = grav_mode == 0 ? ((int)(next_u64(st) % 3u) - 1) : 0;
  if (grav_mode == 1) {
    sol_speed = 8;
    sol_angle = 26 + (int)(next_u64(st) % 14u);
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
  double q1_x = floor(r * 0.30 * 2.0) * 0.5;
  double q1_y = altitude(&probe, q1_x);
  bool use_gate = (next_u64(st) & 1u) != 0 && mid_y >= 2.2 && mid_y <= 6.2;
  Mission m = {
      .name = tr_n,
      .name_en = en_n,
      .target = round(r * 10.0) / 10.0,
      .radius = 0.48,
      .wall = use_gate ? 0.0 : mid_x,
      .height = use_gate ? 0.0 : fmax(1.0, floor((mid_y - 0.9) * 10.0) / 10.0),
      .gate_x = use_gate ? mid_x : 0.0,
      .gate_lo = use_gate ? fmax(0.8, mid_y - 1.1) : 0.0,
      .gate_hi = use_gate ? fmin(7.8, mid_y + 1.1) : 0.0,
      .gate_amp = 0.0,
      .star_count = 2,
      .star_x = {q1_x, mid_x, 0.0},
      .star_y = {fmin(7.5, q1_y), fmin(7.5, mid_y), 0.0},
      .default_gravity = grav_mode,
      .default_wind = wind,
      .pad_x = 0.0,
      .pad_r = 0.0,
      .target_amp = (allow_moving && r >= 9.0 && r <= 14.5) ? 1.1 : 0.0,
  };
  g->custom_mission = m;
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
  g->daily_mode = false;
  g->sandbox_mode = false;
  g->endless_streak = streak;
  if (seed != 0)
    g->endless_seed = seed;
  generate_procedural_mission(g, &g->endless_seed, "Sonsuz Görev",
                              "Endless Mission", streak >= 2);
  return true;
}

static uint32_t today_yyyymmdd(void) {
  time_t now = time(NULL);
  struct tm *lt = localtime(&now);
  if (!lt)
    return 20261228u;
  return (uint32_t)((lt->tm_year + 1900) * 10000 + (lt->tm_mon + 1) * 100 +
                    lt->tm_mday);
}

bool start_daily(Game *g, uint32_t yyyymmdd) {
  if (!g)
    return false;
  uint32_t date = yyyymmdd ? yyyymmdd : today_yyyymmdd();
  Game prev = *g;
  *g = game_start();
  keep_profile(g, &prev);
  if (g->daily_date != date) {
    g->daily_date = date;
    g->daily_cleared = false;
    g->daily_best_score = 0;
  }
  g->daily_mode = true;
  g->endless_mode = false;
  g->sandbox_mode = false;
  uint64_t seed =
      ((uint64_t)date * UINT64_C(0x9e3779b97f4a7c15)) ^ UINT64_C(0xda11cafe);
  generate_procedural_mission(g, &seed, "Günlük Görev", "Daily Challenge",
                              false);
  return true;
}

bool start_sandbox(Game *g) {
  if (!g)
    return false;
  Game prev = *g;
  *g = game_start();
  keep_profile(g, &prev);
  g->sandbox_mode = true;
  g->endless_mode = false;
  g->daily_mode = false;
  g->menu = false;
  g->sandbox_notice = 0;
  if (g->sandbox_mission.target < 4.0 || g->sandbox_mission.target > 16.5)
    g->sandbox_mission = default_sandbox_mission();
  g->sandbox_mission.name = "Özel Görev";
  g->sandbox_mission.name_en = "Custom Mission";
  g->gravity_mode = g->sandbox_mission.default_gravity;
  g->wind_level = g->sandbox_mission.default_wind;
  return true;
}

void sandbox_reset_default(Game *g) {
  if (!g)
    return;
  g->sandbox_mission = default_sandbox_mission();
  g->sandbox_well_repel = false;
  g->sandbox_dirty = true;
  g->sandbox_notice = 3;
  g->gravity_mode = g->sandbox_mission.default_gravity;
  g->wind_level = g->sandbox_mission.default_wind;
  reset_shot_state(g);
}

void sandbox_set_tool(Game *g, int tool) {
  if (!g)
    return;
  if (tool >= SB_TOOL_TARGET && tool <= SB_TOOL_AIM)
    g->sandbox_tool = tool;
}

void sandbox_toggle_well_sign(Game *g) {
  if (!g || !g->sandbox_mode || g->state == FLIGHT)
    return;
  Mission *m = &g->sandbox_mission;
  if (m->well_mu > 0.0) {
    m->well_mu = -10.0;
    g->sandbox_well_repel = true;
  } else if (m->well_mu < 0.0) {
    m->well_mu = 0.0;
    g->sandbox_well_repel = false;
  } else {
    if (m->well_x < 3.0) {
      m->well_x = 8.4;
      m->well_y = 4.6;
    }
    m->well_mu = 12.0;
    m->well_radius = 0.65;
    g->sandbox_well_repel = false;
  }
  g->sandbox_dirty = true;
  g->sandbox_notice = 0;
  reset_shot_state(g);
}

void sandbox_clear_obstacles(Game *g) {
  if (!g || !g->sandbox_mode || g->state == FLIGHT)
    return;
  Mission *m = &g->sandbox_mission;
  m->wall = 0.0;
  m->height = 0.0;
  m->gate_x = 0.0;
  m->gate_lo = 0.0;
  m->gate_hi = 0.0;
  m->gate_amp = 0.0;
  m->pad_x = 0.0;
  m->pad_r = 0.0;
  m->well_mu = 0.0;
  m->star_count = 0;
  for (int i = 0; i < MAX_STARS; ++i) {
    m->star_x[i] = 0.0;
    m->star_y[i] = 0.0;
  }
  g->sandbox_dirty = true;
  g->sandbox_notice = 0;
  reset_shot_state(g);
}

static double clamp_round1(double v, double lo, double hi) {
  double c = fmin(hi, fmax(lo, v));
  return round(c * 10.0) / 10.0;
}

bool sandbox_apply_screen(Game *g, double px, double py) {
  if (!g || !g->sandbox_mode || g->menu || g->state == FLIGHT)
    return false;
  if (px < 82.0 || px > 802.0 || py < 124.0 || py > 484.0)
    return false;
  if (g->sandbox_tool == SB_TOOL_AIM)
    return aim_from_screen(g, px, py);
  double wx = (px - 82.0) / 40.0;
  double wy = (484.0 - py) / 40.0;
  Mission *m = &g->sandbox_mission;
  switch (g->sandbox_tool) {
  case SB_TOOL_TARGET:
    m->target = clamp_round1(wx, 4.0, 16.5);
    m->radius = 0.50;
    break;
  case SB_TOOL_WELL:
    m->well_x = clamp_round1(wx, 3.5, 15.5);
    m->well_y = clamp_round1(wy, 1.5, 7.6);
    m->well_mu = g->sandbox_well_repel ? -10.0 : 12.0;
    m->well_radius = 0.65;
    break;
  case SB_TOOL_WALL:
    m->wall = clamp_round1(wx, 2.5, 15.0);
    m->height = clamp_round1(wy, 0.8, 6.2);
    m->gate_x = 0.0;
    break;
  case SB_TOOL_PAD:
    m->pad_x = clamp_round1(wx, 3.0, 13.0);
    m->pad_r = 0.75;
    break;
  case SB_TOOL_STAR: {
    double sx = clamp_round1(wx, 2.0, 16.5);
    double sy = clamp_round1(wy, 0.7, 7.8);
    if (m->star_count < MAX_STARS) {
      int idx = m->star_count++;
      m->star_x[idx] = sx;
      m->star_y[idx] = sy;
    } else {
      m->star_x[0] = m->star_x[1];
      m->star_y[0] = m->star_y[1];
      m->star_x[1] = m->star_x[2];
      m->star_y[1] = m->star_y[2];
      m->star_x[2] = sx;
      m->star_y[2] = sy;
    }
    break;
  }
  default:
    return false;
  }
  m->default_gravity = g->gravity_mode;
  m->default_wind = g->wind_level;
  g->sandbox_dirty = true;
  g->sandbox_notice = 0;
  reset_shot_state(g);
  return true;
}

int sandbox_hit_toolbar(double px, double py) {
  // Satır 1: 6 araç düğmesi (56 + i*182, 608, 172, 34)
  if (py >= 608.0 && py <= 642.0) {
    for (int i = 0; i < 6; ++i) {
      double x = 56.0 + i * 182.0;
      if (px >= x && px <= x + 172.0)
        return i;
    }
  }
  // Satır 2: 5 işlem düğmesi (56 + j*218, 654, 208, 34)
  if (py >= 654.0 && py <= 688.0) {
    for (int j = 0; j < 5; ++j) {
      double x = 56.0 + j * 218.0;
      if (px >= x && px <= x + 208.0)
        return 6 + j;
    }
  }
  return -1;
}

bool game_save_sandbox_text(const Game *g, const char *path) {
  if (!g || !path || !path[0])
    return false;
  FILE *f = fopen(path, "w");
  if (!f)
    return false;
  const Mission *m = &g->sandbox_mission;
  bool ok =
      fprintf(f,
              "YLW1 %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f "
              "%.2f %.2f %.2f %.2f %d %.2f %.2f %.2f %.2f %.2f %.2f %d %d\n",
              m->target, m->radius, m->wall, m->height, m->gate_x, m->gate_lo,
              m->gate_hi, m->gate_amp, m->pad_x, m->pad_r, m->target_amp,
              m->well_x, m->well_y, m->well_mu, m->well_radius, m->star_count,
              m->star_x[0], m->star_y[0], m->star_x[1], m->star_y[1],
              m->star_x[2], m->star_y[2], g->gravity_mode, g->wind_level) > 0;
  return fclose(f) == 0 && ok;
}

bool game_load_sandbox_text(Game *g, const char *path) {
  if (!g || !path || !path[0])
    return false;
  FILE *f = fopen(path, "r");
  if (!f)
    return false;
  char line[512];
  if (!fgets(line, sizeof line, f)) {
    fclose(f);
    return false;
  }
  fclose(f);
  Mission m = default_sandbox_mission();
  int sc = 0, gm = 0, wl = 0;
  if (sscanf(line,
             "YLW1 %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf "
             "%lf %d %lf %lf %lf %lf %lf %lf %d %d",
             &m.target, &m.radius, &m.wall, &m.height, &m.gate_x, &m.gate_lo,
             &m.gate_hi, &m.gate_amp, &m.pad_x, &m.pad_r, &m.target_amp,
             &m.well_x, &m.well_y, &m.well_mu, &m.well_radius, &sc,
             &m.star_x[0], &m.star_y[0], &m.star_x[1], &m.star_y[1],
             &m.star_x[2], &m.star_y[2], &gm, &wl) != 24)
    return false;
  if (m.target < 4.0 || m.target > 16.5 || m.radius < 0.2 || m.radius > 1.5 ||
      sc < 0 || sc > MAX_STARS || gm < 0 || gm > 2 || wl < -1 || wl > 1)
    return false;
  m.star_count = sc;
  m.default_gravity = gm;
  m.default_wind = wl;
  m.name = "Özel Görev";
  m.name_en = "Custom Mission";
  g->sandbox_mission = m;
  g->sandbox_well_repel = m.well_mu < 0.0;
  g->gravity_mode = gm;
  g->wind_level = wl;
  g->sandbox_dirty = false;
  g->sandbox_notice = 2;
  reset_shot_state(g);
  return true;
}

void reset_mission(Game *g) {
  if (g->sandbox_mode) {
    Game prev = *g;
    *g = game_start();
    keep_profile(g, &prev);
    g->sandbox_mode = true;
    g->gravity_mode = g->sandbox_mission.default_gravity;
    g->wind_level = g->sandbox_mission.default_wind;
    return;
  }
  if (g->endless_mode || g->daily_mode) {
    Mission kept = g->custom_mission;
    bool was_endless = g->endless_mode;
    bool was_daily = g->daily_mode;
    int streak = g->endless_streak;
    Game prev = *g;
    *g = game_start();
    keep_profile(g, &prev);
    g->endless_mode = was_endless;
    g->daily_mode = was_daily;
    g->custom_mission = kept;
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
  double dx = px - 82.0;
  double dy = 484.0 - py;
  if (dx < 8.0)
    dx = 8.0;
  if (dy < 4.0)
    dy = 4.0;
  double deg = atan2(dy, dx) * 180.0 / 3.141592653589793;
  int angle = (int)lround(fmin(70.0, fmax(20.0, deg)));
  double dist = hypot(dx, dy);
  double t = fmin(1.0, fmax(0.0, (dist - 80.0) / 280.0));
  int speed = 8 + (int)lround(t * 5.0);
  bool changed = (angle != g->angle || speed != g->speed || g->state != AIM);
  g->angle = angle;
  g->speed = speed;
  reset_shot_state(g);
  g->drag_px = px;
  g->drag_py = py;
  return changed;
}

int menu_hit_mission(double px, double py) {
  // Sonsuz mod düğmesi (520, 118, 196, 38)
  if (px >= 520.0 && px <= 716.0 && py >= 118.0 && py <= 156.0)
    return LEVELS;
  // Günlük meydan okuma düğmesi (726, 118, 196, 38)
  if (px >= 726.0 && px <= 922.0 && py >= 118.0 && py <= 156.0)
    return LEVELS + 1;
  // Görev Atölyesi düğmesi (932, 118, 198, 38)
  if (px >= 932.0 && px <= 1130.0 && py >= 118.0 && py <= 156.0)
    return LEVELS + 2;
  // 3 sütun x 4 satır (12 görev kartı)
  for (int i = 0; i < LEVELS; i++) {
    int col = i % 3;
    int row = i / 3;
    double x = 62.0 + col * 362.0;
    double y = 194.0 + row * 128.0;
    if (px >= x && px <= x + 344.0 && py >= y && py <= y + 114.0)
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
  reset_shot_state(g);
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
  reset_shot_state(g);
}

bool replay_last_shot(Game *g) {
  if (!g || g->state == FLIGHT || g->count <= 0)
    return false;
  Trial last = g->trials[g->count - 1];
  g->menu = false;
  g->angle = last.angle;
  g->speed = last.speed;
  reset_shot_state(g);
  g->state = FLIGHT;
  g->vx_cur = vx(g);
  g->vy_cur = vy(g);
  g->trail_x[0] = 0.0;
  g->trail_y[0] = 0.0;
  g->trail_count = 1;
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
  char payload[900];
  int n = snprintf(payload, sizeof payload, "YL4 %d %d %d %d %d %d %u %d %d",
                   g->english ? 1 : 0, g->color_mode, g->filter_speed,
                   g->show_guide ? 1 : 0, g->total_score, g->best_streak,
                   g->daily_date, g->daily_cleared ? 1 : 0,
                   g->daily_best_score);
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
  char line[1024];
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
  unsigned int ddate = 0;
  int dclear = 0, dscore = 0;
  if (strncmp(line, "YL2 ", 4) == 0) {
    expected_levels = 6;
    if (sscanf(line, "YL2 %d %d %d %d %d%n", &en, &cm, &fs, &sg, &score,
               &consumed) != 5 ||
        score < 0)
      return false;
  } else if (strncmp(line, "YL3 ", 4) == 0) {
    expected_levels = 8;
    if (sscanf(line, "YL3 %d %d %d %d %d %d%n", &en, &cm, &fs, &sg, &score,
               &streak, &consumed) != 6 ||
        score < 0 || streak < 0)
      return false;
  } else if (strncmp(line, "YL4 ", 4) == 0) {
    expected_levels = LEVELS;
    if (sscanf(line, "YL4 %d %d %d %d %d %d %u %d %d%n", &en, &cm, &fs, &sg,
               &score, &streak, &ddate, &dclear, &dscore, &consumed) != 9 ||
        score < 0 || streak < 0 || dscore < 0)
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
  if (ddate > 0) {
    g->daily_date = ddate;
    g->daily_cleared = dclear != 0;
    g->daily_best_score = dscore;
  }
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
  reset_shot_state(g);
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
    if (g->daily_mode) {
      reset_mission(g);
      return;
    }
    if (g->sandbox_mode) {
      reset_shot_state(g);
      return;
    }
    if (g->level == LEVELS - 1) {
      g->state = COMPLETE;
      return;
    }
    select_mission(g, g->level + 1);
    return;
  }
  reset_shot_state(g);
  g->state = FLIGHT;
  g->vx_cur = vx(g);
  g->vy_cur = vy(g);
  g->trail_x[0] = 0.0;
  g->trail_y[0] = 0.0;
  g->trail_count = 1;
}

static void record_trail(Game *g, double px, double py) {
  if (g->trail_count < TRAIL_MAX) {
    if (g->trail_count > 0) {
      double dx = px - g->trail_x[g->trail_count - 1];
      double dy = py - g->trail_y[g->trail_count - 1];
      if (dx * dx + dy * dy < 0.015)
        return;
    }
    g->trail_x[g->trail_count] = px;
    g->trail_y[g->trail_count] = py < 0.0 ? 0.0 : py;
    ++g->trail_count;
  }
}

static void check_stars_point(Game *g, double px, double py) {
  const Mission *m = active_mission(g);
  for (int i = 0; i < m->star_count && i < MAX_STARS; ++i) {
    if (g->stars_got[i] || m->star_x[i] <= 0.0)
      continue;
    double dx = px - m->star_x[i];
    double dy = py - m->star_y[i];
    if (dx * dx + dy * dy <= 0.65 * 0.65) {
      g->stars_got[i] = true;
      g->stars_collected++;
      g->star_collected = true;
    }
  }
}

static void check_stars_seg(Game *g, double prev_x, double next_x, double x0,
                            double vy_scale) {
  const Mission *m = active_mission(g);
  for (int s = 0; s < m->star_count && s < MAX_STARS; ++s) {
    if (g->stars_got[s] || m->star_x[s] <= 0.0)
      continue;
    double lo = fmax(prev_x, m->star_x[s] - 0.65);
    double hi = fmin(next_x, m->star_x[s] + 0.65);
    if (hi < lo)
      continue;
    for (int i = 0; i <= 12; ++i) {
      double sx = lo + (hi - lo) * ((double)i / 12.0);
      double sy = seg_altitude(g, sx, x0, vy_scale);
      double dx = sx - m->star_x[s];
      double dy = sy - m->star_y[s];
      if (dx * dx + dy * dy <= 0.65 * 0.65) {
        g->stars_got[s] = true;
        g->stars_collected++;
        g->star_collected = true;
        break;
      }
    }
  }
}

static void finish_shot(Game *g, double final_x, double final_y, bool blocked) {
  const Mission *m = active_mission(g);
  g->x = final_x;
  g->y = final_y < 0.0 ? 0.0 : final_y;
  record_trail(g, g->x, g->y);
  double tgt = current_target(g);
  double error = fabs(final_x - tgt);
  g->state = blocked ? BLOCKED : error <= m->radius ? HIT : MISS;
  if (g->state == HIT) {
    const bool precise = error <= m->radius * 0.40;
    const bool all_stars =
        m->star_count > 0 && g->stars_collected >= m->star_count;
    const int stars = 1 + (precise ? 1 : 0) +
                      (g->stars_collected > 0 ? 1 : 0);
    const int prec_bonus =
        (int)lround((1.0 - fmin(1.0, error / fmax(0.01, m->radius))) * 100.0);
    const int star_bonus = g->stars_collected * 150 + (all_stars && m->star_count > 1 ? 100 : 0);
    const int shot_score = 100 + prec_bonus + star_bonus +
                           (g->bounces > 0 ? 75 : 0) +
                           (g->count == 0 ? 50 : 0);
    g->last_shot_score = shot_score;
    if (g->sandbox_mode) {
      // Atölye test atışı kampanya puanını değiştirmez.
    } else {
      g->total_score += shot_score;
    }
    if (g->sandbox_mode) {
      // Atölye durumu korunur.
    } else if (g->endless_mode) {
      g->endless_streak++;
      if (g->endless_streak > g->best_streak)
        g->best_streak = g->endless_streak;
    } else if (g->daily_mode) {
      g->daily_cleared = true;
      if (shot_score > g->daily_best_score)
        g->daily_best_score = shot_score;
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

static void advance_numerical(Game *g, double seconds) {
  const Mission *m = active_mission(g);
  const double grav = gravity_value(g);
  g->sub_accum += seconds;
  int guard = 0;
  while (g->sub_accum >= RK2_DT - 1e-12 && g->state == FLIGHT && guard < 2500) {
    g->sub_accum -= RK2_DT;
    ++guard;
    g->flight_time += RK2_DT;
    if (m->target_amp > 0.0 || m->gate_amp > 0.0)
      g->env_time += RK2_DT;
    double ax1, ay1, ax2, ay2;
    well_accel(m, grav, g->x, g->y, &ax1, &ay1);
    double mx = g->x + g->vx_cur * 0.5 * RK2_DT;
    double my = g->y + g->vy_cur * 0.5 * RK2_DT;
    double mvx = g->vx_cur + ax1 * 0.5 * RK2_DT;
    double mvy = g->vy_cur + ay1 * 0.5 * RK2_DT;
    well_accel(m, grav, mx, my, &ax2, &ay2);
    double nx = g->x + mvx * RK2_DT;
    double ny = g->y + mvy * RK2_DT;
    double nvx = g->vx_cur + ax2 * RK2_DT;
    double nvy = g->vy_cur + ay2 * RK2_DT;

    if (m->well_mu != 0.0) {
      double dx = nx - m->well_x, dy = ny - m->well_y;
      double d2 = dx * dx + dy * dy;
      if (d2 <= 3.6 * 3.6)
        g->in_well = true;
      if (m->well_radius > 0.0 && d2 <= m->well_radius * m->well_radius) {
        finish_shot(g, nx, ny, true);
        return;
      }
    }
    if (m->wall > 0.0 && g->x < m->wall && nx >= m->wall) {
      double f = (m->wall - g->x) / (nx - g->x);
      double wy = g->y + f * (ny - g->y);
      if (wy <= m->height) {
        finish_shot(g, m->wall, wy, true);
        return;
      }
    }
    if (m->gate_x > 0.0 && g->x < m->gate_x && nx >= m->gate_x) {
      double f = (m->gate_x - g->x) / (nx - g->x);
      double gy = g->y + f * (ny - g->y);
      double glo = 0.0, ghi = 0.0;
      current_gate_window(g, &glo, &ghi);
      if (gy <= glo || gy >= ghi) {
        finish_shot(g, m->gate_x, gy, true);
        return;
      }
    }
    if (nx < -0.5 || nx > 18.5 || ny > 12.0 || g->flight_time > 10.0) {
      finish_shot(g, nx, ny, false);
      return;
    }
    if (g->flight_time > 0.015 && ny <= 0.0) {
      double f = (g->y - ny) > 1e-12 ? g->y / (g->y - ny) : 0.0;
      double lx = g->x + f * (nx - g->x);
      if (g->bounces == 0 && m->pad_x > 0.0 && fabs(lx - m->pad_x) <= m->pad_r) {
        g->x = lx;
        g->y = 0.01;
        g->vx_cur = nvx;
        g->vy_cur = fabs(nvy) * BOUNCE_RESTITUTION;
        g->bounces = 1;
        g->bounce_x = lx;
        g->bounce_scale = BOUNCE_RESTITUTION;
        record_trail(g, lx, 0.0);
        check_stars_point(g, lx, 0.0);
        continue;
      }
      check_stars_point(g, lx, 0.0);
      finish_shot(g, lx, 0.0, false);
      return;
    }
    g->x = nx;
    g->y = ny;
    g->vx_cur = nvx;
    g->vy_cur = nvy;
    check_stars_point(g, g->x, g->y);
    record_trail(g, g->x, g->y);
  }
}

void advance(Game *g, double seconds) {
  if (g->state != FLIGHT)
    return;
  const Mission *m = active_mission(g);
  if (uses_numerical_sim(m)) {
    advance_numerical(g, seconds);
    return;
  }
  if (m->target_amp > 0.0)
    g->env_time += seconds;
  g->flight_time += seconds;
  double prev_x = g->x;
  double next_x = g->x + vx(g) * seconds;

  double final_end = 0.0, bx = 0.0;
  bool final_blocked = false;
  predict_trajectory(g, &final_end, &bx, &final_blocked);

  if (g->bounces == 0 && bx > 0.0 && next_x >= bx) {
    check_stars_seg(g, prev_x, bx, 0.0, 1.0);
    g->bounces = 1;
    g->bounce_x = bx;
    g->bounce_scale = BOUNCE_RESTITUTION;
    record_trail(g, bx, 0.0);
    prev_x = bx;
  }

  double clamped = next_x < final_end ? next_x : final_end;
  if (g->bounces > 0)
    check_stars_seg(g, prev_x, clamped, g->bounce_x, g->bounce_scale);
  else
    check_stars_seg(g, prev_x, clamped, 0.0, 1.0);

  if (next_x < final_end) {
    g->x = next_x;
    g->y = capsule_altitude(g, g->x);
    g->vx_cur = vx(g);
    g->vy_cur = vx(g) * tan(capsule_tangent(g, g->x));
    record_trail(g, g->x, g->y);
    return;
  }
  double fy = capsule_altitude(g, final_end);
  finish_shot(g, final_end, fy, final_blocked);
}

bool tick_world(Game *g, double seconds) {
  if (!g || g->menu)
    return false;
  if (g->state == FLIGHT) {
    advance(g, seconds);
    return true;
  }
  const Mission *m = active_mission(g);
  if ((m->target_amp > 0.0 || m->gate_amp > 0.0) && g->state != COMPLETE) {
    g->env_time += seconds;
    return true;
  }
  return false;
}
