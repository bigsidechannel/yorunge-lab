#include "storage.h"
#include <math.h>
#include <mathot/graphics2_adv.h>
#include <mathot/save.h>
#include <stdio.h>
#include <string.h>

static bool set_i64(MtSave *s, const char *k, int64_t v) {
  return mt_save_set(s, k, (MtSaveValue){.type = MT_SAVE_INT, .integer = v}) ==
         MT_SUCCESS;
}
static bool set_num(MtSave *s, const char *k, double v) {
  return mt_save_set(s, k,
                     (MtSaveValue){.type = MT_SAVE_NUMBER, .number = v}) ==
         MT_SUCCESS;
}
static bool set_bl(MtSave *s, const char *k, bool v) {
  return mt_save_set(s, k,
                     (MtSaveValue){.type = MT_SAVE_BOOL, .boolean = v}) ==
         MT_SUCCESS;
}
static bool set_str(MtSave *s, const char *k, const char *v) {
  return mt_save_set(s, k,
                     (MtSaveValue){.type = MT_SAVE_STRING, .string = v}) ==
         MT_SUCCESS;
}

bool storage_save_profile(const Game *g, const char *path) {
  if (!g || !path || !path[0])
    return false;
  MtSave *save = NULL;
  if (mt_save_create(&save) != MT_SUCCESS)
    return false;
  bool ok = set_str(save, "format", "yorunge_profile_v2") &&
            set_bl(save, "english", g->english) &&
            set_i64(save, "color_mode", g->color_mode) &&
            set_i64(save, "filter_speed", g->filter_speed) &&
            set_bl(save, "show_guide", g->show_guide) &&
            set_i64(save, "total_score", g->total_score) &&
            set_i64(save, "best_streak", g->best_streak) &&
            set_i64(save, "daily_date", (int64_t)g->daily_date) &&
            set_bl(save, "daily_cleared", g->daily_cleared) &&
            set_i64(save, "daily_best_score", g->daily_best_score);
  for (int i = 0; ok && i < LEVELS; ++i) {
    char k_cl[32], k_st[32], k_er[32];
    snprintf(k_cl, sizeof k_cl, "m%d.cleared", i);
    snprintf(k_st, sizeof k_st, "m%d.stars", i);
    snprintf(k_er, sizeof k_er, "m%d.error", i);
    ok = set_bl(save, k_cl, g->cleared[i]) &&
         set_i64(save, k_st, g->best_stars[i]) &&
         set_num(save, k_er, g->best_error[i]);
  }
  if (ok)
    ok = mt_save_write_file(save, path) == MT_SUCCESS;
  mt_save_destroy(save);
  return ok;
}

bool storage_load_profile(Game *g, const char *path) {
  if (!g || !path || !path[0])
    return false;
  MtSave *save = NULL;
  if (mt_save_read_file(path, &save) != MT_SUCCESS)
    return false;
  const char *fmt = NULL;
  bool en = false, sg = false, dclear = false;
  int64_t cm = 0, fs = 0, score = 0, streak = 0, ddate = 0, dscore = 0;
  bool ok = mt_save_get_string(save, "format", &fmt) == MT_SUCCESS &&
            strcmp(fmt, "yorunge_profile_v2") == 0 &&
            mt_save_get_bool(save, "english", &en) == MT_SUCCESS &&
            mt_save_get_int(save, "color_mode", &cm) == MT_SUCCESS &&
            mt_save_get_int(save, "filter_speed", &fs) == MT_SUCCESS &&
            mt_save_get_bool(save, "show_guide", &sg) == MT_SUCCESS &&
            mt_save_get_int(save, "total_score", &score) == MT_SUCCESS &&
            mt_save_get_int(save, "best_streak", &streak) == MT_SUCCESS &&
            mt_save_get_int(save, "daily_date", &ddate) == MT_SUCCESS &&
            mt_save_get_bool(save, "daily_cleared", &dclear) == MT_SUCCESS &&
            mt_save_get_int(save, "daily_best_score", &dscore) == MT_SUCCESS &&
            score >= 0 && streak >= 0 && ddate >= 0 && dscore >= 0;
  bool cl[LEVELS] = {0};
  int st[LEVELS] = {0};
  double be[LEVELS];
  for (int i = 0; i < LEVELS; ++i)
    be[i] = -1.0;
  for (int i = 0; ok && i < LEVELS; ++i) {
    char k_cl[32], k_st[32], k_er[32];
    snprintf(k_cl, sizeof k_cl, "m%d.cleared", i);
    snprintf(k_st, sizeof k_st, "m%d.stars", i);
    snprintf(k_er, sizeof k_er, "m%d.error", i);
    int64_t sv = 0;
    ok = mt_save_get_bool(save, k_cl, &cl[i]) == MT_SUCCESS &&
         mt_save_get_int(save, k_st, &sv) == MT_SUCCESS &&
         mt_save_get_number(save, k_er, &be[i]) == MT_SUCCESS && sv >= 0 &&
         sv <= 3;
    st[i] = (int)sv;
  }
  mt_save_destroy(save);
  if (!ok)
    return false;
  g->english = en;
  g->color_mode = (cm == 1) ? 1 : 0;
  set_speed_filter(g, (int)fs);
  g->show_guide = sg;
  g->total_score = (int)score;
  g->best_streak = (int)streak;
  if (ddate > 0) {
    g->daily_date = (uint32_t)ddate;
    g->daily_cleared = dclear;
    g->daily_best_score = (int)dscore;
  }
  for (int i = 0; i < LEVELS; ++i) {
    g->cleared[i] = cl[i];
    g->best_stars[i] = st[i];
    g->best_error[i] = be[i];
  }
  return true;
}

bool storage_save_sandbox(const Game *g, const char *path) {
  if (!g || !path || !path[0])
    return false;
  MtSave *save = NULL;
  if (mt_save_create(&save) != MT_SUCCESS)
    return false;
  const Mission *m = &g->sandbox_mission;
  bool ok = set_str(save, "format", "yorunge_workshop_v1") &&
            set_num(save, "target", m->target) &&
            set_num(save, "radius", m->radius) &&
            set_num(save, "wall", m->wall) &&
            set_num(save, "height", m->height) &&
            set_num(save, "gate_x", m->gate_x) &&
            set_num(save, "gate_lo", m->gate_lo) &&
            set_num(save, "gate_hi", m->gate_hi) &&
            set_num(save, "gate_amp", m->gate_amp) &&
            set_num(save, "pad_x", m->pad_x) &&
            set_num(save, "pad_r", m->pad_r) &&
            set_num(save, "target_amp", m->target_amp) &&
            set_num(save, "well_x", m->well_x) &&
            set_num(save, "well_y", m->well_y) &&
            set_num(save, "well_mu", m->well_mu) &&
            set_num(save, "well_radius", m->well_radius) &&
            set_i64(save, "star_count", m->star_count) &&
            set_i64(save, "gravity_mode", g->gravity_mode) &&
            set_i64(save, "wind_level", g->wind_level);
  for (int i = 0; ok && i < MAX_STARS; ++i) {
    char kx[24], ky[24];
    snprintf(kx, sizeof kx, "star%d.x", i);
    snprintf(ky, sizeof ky, "star%d.y", i);
    ok = set_num(save, kx, m->star_x[i]) && set_num(save, ky, m->star_y[i]);
  }
  if (ok)
    ok = mt_save_write_file(save, path) == MT_SUCCESS;
  mt_save_destroy(save);
  return ok;
}

bool storage_load_sandbox(Game *g, const char *path) {
  if (!g || !path || !path[0])
    return false;
  MtSave *save = NULL;
  if (mt_save_read_file(path, &save) != MT_SUCCESS)
    return false;
  const char *fmt = NULL;
  Mission m = {0};
  int64_t sc = 0, gm = 0, wl = 0;
  bool ok = mt_save_get_string(save, "format", &fmt) == MT_SUCCESS &&
            strcmp(fmt, "yorunge_workshop_v1") == 0 &&
            mt_save_get_number(save, "target", &m.target) == MT_SUCCESS &&
            mt_save_get_number(save, "radius", &m.radius) == MT_SUCCESS &&
            mt_save_get_number(save, "wall", &m.wall) == MT_SUCCESS &&
            mt_save_get_number(save, "height", &m.height) == MT_SUCCESS &&
            mt_save_get_number(save, "gate_x", &m.gate_x) == MT_SUCCESS &&
            mt_save_get_number(save, "gate_lo", &m.gate_lo) == MT_SUCCESS &&
            mt_save_get_number(save, "gate_hi", &m.gate_hi) == MT_SUCCESS &&
            mt_save_get_number(save, "gate_amp", &m.gate_amp) == MT_SUCCESS &&
            mt_save_get_number(save, "pad_x", &m.pad_x) == MT_SUCCESS &&
            mt_save_get_number(save, "pad_r", &m.pad_r) == MT_SUCCESS &&
            mt_save_get_number(save, "target_amp", &m.target_amp) ==
                MT_SUCCESS &&
            mt_save_get_number(save, "well_x", &m.well_x) == MT_SUCCESS &&
            mt_save_get_number(save, "well_y", &m.well_y) == MT_SUCCESS &&
            mt_save_get_number(save, "well_mu", &m.well_mu) == MT_SUCCESS &&
            mt_save_get_number(save, "well_radius", &m.well_radius) ==
                MT_SUCCESS &&
            mt_save_get_int(save, "star_count", &sc) == MT_SUCCESS &&
            mt_save_get_int(save, "gravity_mode", &gm) == MT_SUCCESS &&
            mt_save_get_int(save, "wind_level", &wl) == MT_SUCCESS;
  for (int i = 0; ok && i < MAX_STARS; ++i) {
    char kx[24], ky[24];
    snprintf(kx, sizeof kx, "star%d.x", i);
    snprintf(ky, sizeof ky, "star%d.y", i);
    ok = mt_save_get_number(save, kx, &m.star_x[i]) == MT_SUCCESS &&
         mt_save_get_number(save, ky, &m.star_y[i]) == MT_SUCCESS;
  }
  mt_save_destroy(save);
  if (!ok || m.target < 4.0 || m.target > 16.5 || m.radius < 0.2 ||
      m.radius > 1.5 || sc < 0 || sc > MAX_STARS || gm < 0 || gm > 2 ||
      wl < -1 || wl > 1)
    return false;
  m.star_count = (int)sc;
  m.default_gravity = (int)gm;
  m.default_wind = (int)wl;
  m.name = "Özel Görev";
  m.name_en = "Custom Mission";
  g->sandbox_mission = m;
  g->sandbox_well_repel = m.well_mu < 0.0;
  g->gravity_mode = (int)gm;
  g->wind_level = (int)wl;
  g->sandbox_dirty = false;
  g->sandbox_notice = 2;
  return true;
}

double storage_compute_target_light(const Game *g) {
  if (!g)
    return 0.0;
  const Mission *m = active_mission(g);
  MtOccluder2 occ[4];
  size_t occ_n = 0;
  if (m->wall > 0.0 && m->height > 0.0) {
    occ[occ_n++] = (MtOccluder2){{(float)m->wall, 0.0f},
                                 {(float)m->wall, (float)m->height}};
  }
  if (m->gate_x > 0.0) {
    double glo = 0.0, ghi = 0.0;
    current_gate_window(g, &glo, &ghi);
    if (glo > 0.0)
      occ[occ_n++] = (MtOccluder2){{(float)m->gate_x, 0.0f},
                                   {(float)m->gate_x, (float)glo}};
    occ[occ_n++] = (MtOccluder2){{(float)m->gate_x, (float)ghi},
                                 {(float)m->gate_x, 9.5f}};
  }
  if (m->well_mu != 0.0 && m->well_radius > 0.0) {
    float r = (float)m->well_radius;
    occ[occ_n++] = (MtOccluder2){{(float)m->well_x, (float)m->well_y - r},
                                 {(float)m->well_x, (float)m->well_y + r}};
  }
  // Uçuşta kapsül ışık kaynağıdır; nişanda fırlatma rampasından hedefe görüş
  // hattı ölçülür.
  MtVec2 src = g->state == FLIGHT
                   ? (MtVec2){(float)g->x, (float)fmax(0.25, g->y)}
                   : (MtVec2){0.2f, 0.35f};
  MtLight2 light = {.position = src, .radius = 22.0f, .intensity = 1.0f};
  MtVec2 dst = {(float)current_target(g), 0.15f};
  float level = 0.0f;
  if (mt_light2_sample(light, dst, occ, occ_n, &level) != MT_SUCCESS)
    return 0.0;
  return (double)level;
}
