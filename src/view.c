#include "view.h"
#include <cairo.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
typedef struct {
  int bg, panel, grid, ink, dim, mint, amber, blue, gold, cyan, violet;
} Palette;
static Palette active_palette(const Game *g) {
  if (g->color_mode == 1) {
    return (Palette){
        .bg = 0x050811,
        .panel = 0x0e1729,
        .grid = 0x263854,
        .ink = 0xffffff,
        .dim = 0xc5d4ec,
        .mint = 0x00e5ff,
        .amber = 0xffea00,
        .blue = 0x9cb8ff,
        .gold = 0xffea00,
        .cyan = 0x00e5ff,
        .violet = 0xff80ff,
    };
  }
  return (Palette){
      .bg = 0x090f1e,
      .panel = 0x121e34,
      .grid = 0x22334d,
      .ink = 0xf1f6ff,
      .dim = 0xa3b5d2,
      .mint = 0x60efc6,
      .amber = 0xffb670,
      .blue = 0x83a4ff,
      .gold = 0xffd75e,
      .cyan = 0x43e8ff,
      .violet = 0xb47cff,
  };
}
static const char *tr(const Game *g, const char *turkish, const char *english) {
  return g->english ? english : turkish;
}
static void color(cairo_t *c, int rgb) {
  cairo_set_source_rgb(c, (rgb >> 16) / 255., ((rgb >> 8) & 255) / 255.,
                       (rgb & 255) / 255.);
}
static void color_a(cairo_t *c, int rgb, double alpha) {
  cairo_set_source_rgba(c, (rgb >> 16) / 255., ((rgb >> 8) & 255) / 255.,
                        (rgb & 255) / 255., alpha);
}
static void box(cairo_t *c, double x, double y, double w, double h, int col) {
  color(c, col);
  cairo_rectangle(c, x, y, w, h);
  cairo_fill(c);
}
static void dot(cairo_t *c, double x, double y, double size, int col) {
  color(c, col);
  cairo_arc(c, x, y, size, 0, 6.284);
  cairo_fill(c);
}
static void label(cairo_t *c, double x, double y, int size, int col,
                  const char *fmt, ...) {
  char s[180];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(s, sizeof s, fmt, ap);
  va_end(ap);
  cairo_select_font_face(c, "DejaVu Sans", CAIRO_FONT_SLANT_NORMAL,
                         size >= 20 ? CAIRO_FONT_WEIGHT_BOLD
                                    : CAIRO_FONT_WEIGHT_NORMAL);
  cairo_set_font_size(c, size);
  color(c, col);
  cairo_move_to(c, x, y);
  cairo_show_text(c, s);
  cairo_new_path(c);
}
static double X(double x) { return 82 + 40 * x; }
static double Y(double y) { return 484 - 40 * y; }

static void draw_star_icon(cairo_t *c, double cx, double cy, double r, int col,
                           double alpha) {
  color_a(c, col, alpha);
  cairo_move_to(c, cx, cy - r);
  cairo_line_to(c, cx + r * 0.34, cy - r * 0.34);
  cairo_line_to(c, cx + r, cy);
  cairo_line_to(c, cx + r * 0.34, cy + r * 0.34);
  cairo_line_to(c, cx, cy + r);
  cairo_line_to(c, cx - r * 0.34, cy + r * 0.34);
  cairo_line_to(c, cx - r, cy);
  cairo_line_to(c, cx - r * 0.34, cy - r * 0.34);
  cairo_close_path(c);
  cairo_fill(c);
}

static void draw_capsule(cairo_t *c, const Game *g, Palette pal, double px,
                         double py) {
  double theta = capsule_tangent(g, g->x);
  if (g->state == FLIGHT && g->trail_count > 2) {
    int start = g->trail_count > 6 ? g->trail_count - 6 : 0;
    for (int i = start; i < g->trail_count - 1; ++i) {
      int k = g->trail_count - 1 - i;
      double bpx = X(g->trail_x[i]), bpy = Y(g->trail_y[i]);
      color_a(c, k <= 2 ? pal.amber : pal.blue, fmax(0.1, 0.55 - 0.09 * k));
      cairo_arc(c, bpx, bpy, fmax(1.5, 4.2 - 0.5 * k), 0, 6.284);
      cairo_fill(c);
    }
  } else if (g->state == FLIGHT) {
    for (int i = 1; i <= 5; i++) {
      double bx = g->x - 0.14 * i;
      if (bx < 0)
        break;
      double bpx = X(bx), bpy = Y(capsule_altitude(g, bx));
      color_a(c, i <= 2 ? pal.amber : pal.blue, 0.55 - 0.09 * i);
      cairo_arc(c, bpx, bpy, 4.2 - 0.5 * i, 0, 6.284);
      cairo_fill(c);
    }
  } else if (g->state == HIT || g->state == BLOCKED || g->state == MISS) {
    int spark = g->state == HIT       ? pal.mint
                : g->state == BLOCKED ? pal.amber
                                      : pal.blue;
    color_a(c, spark, 0.45);
    cairo_set_line_width(c, 2.0);
    cairo_arc(c, px, py, 16, 0, 6.284);
    cairo_stroke(c);
  }
  cairo_save(c);
  cairo_translate(c, px, py);
  cairo_rotate(c, -theta);
  if (g->state == FLIGHT) {
    color(c, pal.amber);
    cairo_move_to(c, -11, -3.5);
    cairo_line_to(c, -20, 0);
    cairo_line_to(c, -11, 3.5);
    cairo_close_path(c);
    cairo_fill(c);
  }
  color(c, pal.blue);
  cairo_move_to(c, -10, -4);
  cairo_line_to(c, -14, -9);
  cairo_line_to(c, -5, -5);
  cairo_close_path(c);
  cairo_fill(c);
  cairo_move_to(c, -10, 4);
  cairo_line_to(c, -14, 9);
  cairo_line_to(c, -5, 5);
  cairo_close_path(c);
  cairo_fill(c);
  color(c, pal.ink);
  cairo_move_to(c, 13, 0);
  cairo_line_to(c, 4, -5.5);
  cairo_line_to(c, -10, -5);
  cairo_line_to(c, -10, 5);
  cairo_line_to(c, 4, 5.5);
  cairo_close_path(c);
  cairo_fill(c);
  dot(c, 2, 0, 2.8, pal.bg);
  dot(c, 2.5, 0, 1.6, pal.mint);
  cairo_restore(c);
}

static void draw_gravity_well(cairo_t *c, const Game *g, const Mission *m,
                              Palette pal) {
  if (m->well_mu == 0.0)
    return;
  double wx = X(m->well_x), wy = Y(m->well_y);
  double core_r = fmax(12.0, 40.0 * m->well_radius);
  int ring_col = m->well_mu > 0.0 ? pal.violet : pal.cyan;
  // Eşmerkezli çekim/itme alan halkaları
  for (int k = 3; k >= 1; --k) {
    double rr = core_r + k * 28.0;
    color_a(c, ring_col, 0.06 + (4 - k) * 0.04);
    cairo_arc(c, wx, wy, rr, 0, 6.284);
    cairo_fill(c);
    color_a(c, ring_col, 0.22 + (4 - k) * 0.08);
    cairo_set_line_width(c, 1.2);
    cairo_arc(c, wx, wy, rr, 0, 6.284);
    cairo_stroke(c);
  }
  // Çekirdek
  dot(c, wx, wy, core_r, m->well_mu > 0.0 ? 0x160b2e : 0x0b2a3c);
  color(c, ring_col);
  cairo_set_line_width(c, 2.2);
  cairo_arc(c, wx, wy, core_r, 0, 6.284);
  cairo_stroke(c);
  label(c, wx - 28, wy - core_r - 8, 11, ring_col, "%s",
        m->well_mu > 0.0 ? tr(g, "ÇEKİM (+)", "PULL (+)")
                         : tr(g, "İTME (-)", "PUSH (-)"));
}

static void plot(cairo_t *c, const Game *g, const Mission *m, Palette pal) {
  box(c, 32, 94, 812, 448, pal.panel);
  const int planet_col = g->gravity_mode == 1 ? pal.amber
                         : g->gravity_mode == 2 ? pal.dim
                                                : pal.blue;
  color_a(c, planet_col, 0.11);
  cairo_arc(c, 710, 210, 56, 0, 6.284);
  cairo_fill(c);
  color_a(c, pal.mint, 0.10);
  cairo_set_line_width(c, 1.5);
  cairo_arc(c, 710, 210, 74, -0.5, 2.6);
  cairo_stroke(c);
  for (int i = 0; i <= 18; i++) {
    box(c, X(i), 124, 1, 360, pal.grid);
    if (i % 2 == 0)
      label(c, X(i) - 6, 508, 13, pal.dim, "%d", i);
  }
  for (int i = 0; i <= 9; i++) {
    box(c, 82, Y(i), 720, 1, pal.grid);
    if (i % 2 == 0)
      label(c, 56, Y(i) + 5, 13, pal.dim, "%d", i);
  }
  label(c, 48, 119, 13, pal.dim, "y (m)");
  label(c, 771, 530, 13, pal.dim, "x (m)");
  for (int i = 1; i < 72; i++)
    dot(c, 86 + (i * 137) % 707, 128 + (i * 71) % 323, i % 3 == 0 ? 1.3 : .7,
        i % 5 == 0 ? 0x6f89b0 : 0x506788);
  box(c, 82, 484, 720, 2, pal.dim);

  // Çekim kuyusu arka planda çizilir
  draw_gravity_well(c, g, m, pal);

  // Hareketli hedef rayı
  if (m->target_amp > 0.0) {
    double rlo = X(m->target - m->target_amp);
    double rhi = X(m->target + m->target_amp);
    color_a(c, pal.mint, 0.28);
    cairo_rectangle(c, rlo, 483, rhi - rlo, 5);
    cairo_fill(c);
  }

  // Zıplama platformu
  if (m->pad_x > 0.0) {
    double bx = X(m->pad_x);
    double bw = 80.0 * m->pad_r;
    color_a(c, pal.cyan, 0.20);
    cairo_rectangle(c, bx - bw * 0.5, 474, bw, 14);
    cairo_fill(c);
    box(c, bx - bw * 0.5, 479, bw, 7, pal.cyan);
    color(c, pal.bg);
    cairo_set_line_width(c, 1.8);
    cairo_move_to(c, bx - 8, 484);
    cairo_line_to(c, bx, 480);
    cairo_line_to(c, bx + 8, 484);
    cairo_stroke(c);
    label(c, bx - 22, 472, 11, pal.cyan, "%s", tr(g, "SEKME", "BOUNCE"));
  }

  // Hedef iniş bölgesi + MtLight2 2B görüş hattı aydınlatma halesi
  double tgt = current_target(g);
  double tx = X(tgt);
  if (g->target_light > 0.05) {
    double glow = fmin(1.0, g->target_light);
    color_a(c, pal.mint, 0.14 * glow);
    cairo_arc(c, tx, 482.0, 26.0 + 18.0 * glow, 3.14159, 6.28318);
    cairo_fill(c);
  }
  box(c, tx - 40 * m->radius, 480, 80 * m->radius, 9, pal.mint);
  box(c, tx, 438, 2, 42, pal.mint);
  box(c, tx, 438, 21, 12, pal.mint);
  label(c, tx - 24, 428, 14, pal.mint, "%.1f m", tgt);

  if (m->wall != 0.0) {
    double x = X(m->wall), y = Y(m->height);
    box(c, x - 3, y, 6, 484 - y, pal.amber);
    label(c, x - 58, y + 18, 13, pal.amber, "%.1f m", m->height);
  }

  if (m->gate_x > 0.0) {
    double glo = 0.0, ghi = 0.0;
    current_gate_window(g, &glo, &ghi);
    double gx = X(m->gate_x);
    double y_lo = Y(glo);
    double y_hi = Y(ghi);
    box(c, gx - 4, y_lo, 8, fmax(0.0, 484.0 - y_lo), pal.amber);
    box(c, gx - 4, 124, 8, fmax(0.0, y_hi - 124.0), pal.amber);
    color_a(c, pal.mint, m->gate_amp > 0.0 ? 0.45 : 0.25);
    cairo_set_line_width(c, 2.0);
    cairo_move_to(c, gx, y_hi + 2);
    cairo_line_to(c, gx, y_lo - 2);
    cairo_stroke(c);
    label(c, gx + 10, y_hi + 16, 12, pal.amber, "%.1f–%.1f m", glo, ghi);
  }

  // Çoklu bonus enerji yıldızları (1..3)
  for (int i = 0; i < m->star_count && i < MAX_STARS; ++i) {
    if (m->star_x[i] <= 0.0)
      continue;
    double sx = X(m->star_x[i]), sy = Y(m->star_y[i]);
    if (!g->stars_got[i]) {
      color_a(c, pal.gold, 0.22);
      cairo_arc(c, sx, sy, 14, 0, 6.284);
      cairo_fill(c);
      draw_star_icon(c, sx, sy, 10.0, pal.gold, 1.0);
    } else {
      color_a(c, pal.mint, 0.55);
      cairo_set_line_width(c, 1.8);
      cairo_arc(c, sx, sy, 9.5, 0, 6.284);
      cairo_stroke(c);
      draw_star_icon(c, sx, sy, 5.0, pal.mint, 0.75);
    }
  }

  // Öngörü eğrisi (parabol, sekme veya çekim kuyusu RK2)
  double px_buf[200], py_buf[200];
  int pn = predict_curve(g, px_buf, py_buf, 200, NULL, NULL);
  if (pn >= 2) {
    cairo_set_line_width(c, 2.2);
    color_a(c, m->well_mu != 0.0 ? pal.violet : pal.blue,
            g->show_guide ? 0.90 : 0.65);
    cairo_set_dash(c, (double[]){6, 6}, 2, 0);
    for (int i = 0; i < pn; ++i) {
      if (i == 0)
        cairo_move_to(c, X(px_buf[i]), Y(py_buf[i]));
      else
        cairo_line_to(c, X(px_buf[i]), Y(py_buf[i]));
    }
    cairo_stroke(c);
    cairo_set_dash(c, NULL, 0, 0);
  }

  if (g->dragging_aim && g->state != FLIGHT) {
    color_a(c, pal.mint, 0.75);
    cairo_set_line_width(c, 2.0);
    cairo_move_to(c, X(0.0), Y(0.0));
    cairo_line_to(c, g->drag_px, g->drag_py);
    cairo_stroke(c);
    cairo_arc(c, g->drag_px, g->drag_py, 7.0, 0, 6.284);
    cairo_stroke(c);
  }

  // Gerçekleşen uçuş izi (RK2 veya analitik)
  color(c, pal.mint);
  cairo_set_line_width(c, 2.6);
  if (g->trail_count >= 2 && (m->well_mu != 0.0 || m->gate_amp > 0.0)) {
    for (int i = 0; i < g->trail_count; ++i) {
      if (i == 0)
        cairo_move_to(c, X(g->trail_x[i]), Y(g->trail_y[i]));
      else
        cairo_line_to(c, X(g->trail_x[i]), Y(g->trail_y[i]));
    }
    cairo_stroke(c);
  } else if (g->x > 0.0) {
    for (int i = 0; i <= 140; i++) {
      double x = g->x * i / 140.0;
      double y = capsule_altitude(g, x);
      if (i == 0)
        cairo_move_to(c, X(x), Y(y));
      else
        cairo_line_to(c, X(x), Y(y));
    }
    cairo_stroke(c);
  }

  double cx = X(g->x), cy = Y(capsule_altitude(g, g->x));
  draw_capsule(c, g, pal, cx, cy);
  if (m->well_mu != 0.0)
    label(c, 103, 150, 17, pal.violet,
          m->well_mu > 0.0 ? tr(g, "Yörünge alanı: Çekim sapanı (RK2)",
                                "Orbital field: Gravity slingshot (RK2)")
                           : tr(g, "Yörünge alanı: İtici çekirdek (RK2)",
                                "Orbital field: Repulsor core (RK2)"));
  else
    label(c, 103, 150, 19, pal.ink, "y = %.4f x² + %.3f x", curvature(g),
          slope(g));

  // Canlı uçuş telemetrisi
  if (g->state == FLIGHT) {
    double spd = hypot(g->vx_cur, g->vy_cur);
    label(c, 456, 150, 13, pal.mint,
          tr(g, "v=%.1f m/s · y=%.1f m · t=%.2f s · %d/%d yıldız",
             "v=%.1f m/s · y=%.1f m · t=%.2f s · %d/%d stars"),
          spd, capsule_altitude(g, g->x), g->flight_time, g->stars_collected,
          m->star_count);
  } else if (g->wind_level != 0) {
    label(c, 650, 150, 14, pal.amber,
          g->wind_level > 0 ? tr(g, "Rüzgar → +1 m/s", "Wind → +1 m/s")
                            : tr(g, "Rüzgar ← -1 m/s", "Wind ← -1 m/s"));
  }
}

static void draw_sandbox_panel(cairo_t *c, const Game *g, Palette pal) {
  const Mission *m = active_mission(g);
  box(c, 32, 562, 1136, 166, pal.panel);
  label(c, 56, 593, 19, pal.violet, "%s",
        tr(g, "Görev Atölyesi — Özel Bölüm Editörü",
           "Mission Workshop — Custom Level Editor"));
  const char *notice = "";
  int ncol = pal.mint;
  if (g->sandbox_notice == 1)
    notice = tr(g, "Kaydedildi (MtSave)", "Saved (MtSave)");
  else if (g->sandbox_notice == 2)
    notice = tr(g, "Yüklendi (MtSave)", "Loaded (MtSave)");
  else if (g->sandbox_notice == 3)
    notice = tr(g, "Varsayılan şablon yüklendi", "Default template restored");
  else if (g->sandbox_notice == 4) {
    notice = tr(g, "Kayıt bulunamadı veya bozuk", "Save missing or corrupt");
    ncol = pal.amber;
  } else if (g->sandbox_dirty) {
    notice = tr(g, "Kaydedilmemiş değişiklik var", "Unsaved changes");
    ncol = pal.amber;
  }
  if (notice[0])
    label(c, 456, 593, 14, ncol, "%s", notice);
  label(c, 856, 593, 13, pal.dim,
        tr(g, "Görüş ışığı: %.0f%% · Yıldız: %d/3",
           "Sight light: %.0f%% · Stars: %d/3"),
        g->target_light * 100.0, m->star_count);

  const char *tool_tr[6] = {"[1] Hedef", "[2] Kuyu",   "[3] Duvar",
                            "[4] Sekme", "[5] Yıldız", "[6] Nişan/Atış"};
  const char *tool_en[6] = {"[1] Target", "[2] Well",  "[3] Wall",
                            "[4] Bounce", "[5] Star",  "[6] Aim/Fire"};
  for (int i = 0; i < 6; ++i) {
    double x = 56.0 + i * 182.0;
    bool sel = g->sandbox_tool == i;
    box(c, x, 608, 172, 34, sel ? pal.violet : 0x16243d);
    label(c, x + 14, 630, 14, sel ? pal.bg : pal.ink, "%s",
          g->english ? tool_en[i] : tool_tr[i]);
  }

  const char *well_lbl =
      m->well_mu > 0.0
          ? tr(g, "[X] Kuyu: Çekim (+)", "[X] Well: Pull (+)")
      : m->well_mu < 0.0
          ? tr(g, "[X] Kuyu: İtme (-)", "[X] Well: Push (-)")
          : tr(g, "[X] Kuyu: Kapalı", "[X] Well: Off");
  const char *acts[5] = {
      well_lbl,
      tr(g, "[Z] Engelleri Temizle", "[Z] Clear Obstacles"),
      tr(g, "[O] Kaydet", "[O] Save Mission"),
      tr(g, "[U] Yükle", "[U] Load Mission"),
      tr(g, "Varsayılan Şablon", "Default Template"),
  };
  for (int j = 0; j < 5; ++j) {
    double x = 56.0 + j * 218.0;
    box(c, x, 654, 208, 34, 0x132037);
    label(c, x + 12, 676, 13, j == 0 ? pal.cyan : pal.ink, "%s", acts[j]);
  }
  label(c, 56, 713, 13, pal.dim, "%s",
        tr(g,
           "Grafiğe tıklayıp nesne yerleştir; [6] veya Boşluk ile test atışı yap; M ile menüye dön.",
           "Click the plot to place objects; press [6] or Space to test-fire; press M for menu."));
}

static void stats(cairo_t *c, const Game *g, Palette pal) {
  if (g->sandbox_mode) {
    draw_sandbox_panel(c, g, pal);
    return;
  }
  box(c, 32, 562, 1136, 166, pal.panel);
  label(c, 56, 594, 20, pal.ink, "%s", tr(g, "Deney kaydı", "Experiment Log"));
  if (g->filter_speed == 0)
    label(c, 232, 594, 14, pal.blue, "%s",
          tr(g, "Filtre: Tüm hızlar (F)", "Filter: All speeds (F)"));
  else
    label(c, 232, 594, 14, pal.mint,
          tr(g, "Filtre: %d m/s (F)", "Filter: %d m/s (F)"), g->filter_speed);
  label(c, 856, 594, 13, pal.dim, "%s",
        tr(g, "K: Tekrar Kaydet · V: Tekrar Doğrula",
           "K: Save Replay · V: Verify Replay"));
  TrialStats st = trial_stats(g);
  int slot = 0;
  for (int i = 0; i < g->count; i++) {
    Trial t = g->trials[i];
    if (g->filter_speed != 0 && t.speed != g->filter_speed)
      continue;
    double h = fmax(3, fmin(70, t.error * 4.5));
    double x = 426 + slot * 61;
    slot++;
    box(c, x, 674 - h, 36, h,
        t.result == HIT       ? pal.mint
        : t.result == BLOCKED ? pal.amber
                              : pal.blue);
    label(c, x, 666 - h, 13, pal.ink, "%.2f", t.error);
    label(c, x, 702, 12, pal.dim, "%d°/%d", t.angle, t.speed);
  }
  label(c, 56, 628, 15, pal.dim,
        tr(g, "Örneklem: %d atış   /   %d isabet",
           "Sample: %d shots   /   %d hits"),
        st.count, st.hits);
  if (st.count > 0)
    label(c, 56, 662, 17, pal.ink,
          tr(g, "Ortalama mutlak hata: %.2f m", "Mean absolute error: %.2f m"),
          st.mean_error);
  else
    label(c, 56, 662, 15, pal.amber,
          g->filter_speed == 0
              ? tr(g, "Fareyle sürükle-bırak ya da Boşluk ile fırlat.",
                   "Drag & release with mouse or press Space to launch.")
              : tr(g, "Seçilen %d m/s hızında atış yok.",
                   "No shots at %d m/s yet."),
          g->filter_speed);
  label(c, 56, 702, 14, pal.dim, "%s",
        tr(g, "Sütun: hata (m)", "Bar: error (m)"));
  if (st.count == 0)
    label(c, 438, 652, 17, pal.dim, "%s",
          g->filter_speed == 0
              ? tr(g, "İlk atıştan sonra sonuçlar burada görünecek.",
                   "Results will appear here after your first shot.")
              : tr(g, "F ile filtreyi değiştir veya bu hızda yeni atış yap.",
                   "Press F to change filter or fire at this speed."));
}

static void draw_menu(cairo_t *c, const Game *g, Palette pal) {
  box(c, 32, 94, 1136, 634, pal.panel);
  label(c, 62, 142, 23, pal.ink, "%s",
        tr(g, "Ana Menü — 12 Görev Kampanyası", "Main Menu — 12 Mission Campaign"));
  int total_stars = 0;
  for (int i = 0; i < LEVELS; i++)
    total_stars += g->best_stars[i];
  label(c, 62, 172, 13, pal.dim,
        tr(g, "Toplam: %d puan · %d/%d yıldız · Tıkla veya oklarla seç · M Dön",
           "Total: %d pts · %d/%d stars · Click or arrows to pick · M Back"),
        g->total_score, total_stars, LEVELS * 3);

  // Sonsuz (520,118,196,38), Günlük (726,118,196,38), Atölye (932,118,198,38)
  box(c, 520, 118, 196, 38, g->endless_mode ? pal.mint : 0x1a2d4d);
  label(c, 532, 142, 13, g->endless_mode ? pal.bg : pal.cyan,
        tr(g, "[N] Sonsuz · Seri: %d", "[N] Endless · %d"), g->best_streak);
  box(c, 726, 118, 196, 38, g->daily_mode ? pal.mint : 0x1a2d4d);
  label(c, 738, 142, 13, g->daily_mode ? pal.bg : pal.gold,
        g->daily_cleared
            ? tr(g, "[D] Günlük · %d p", "[D] Daily · %d pts")
            : tr(g, "[D] Günlük Görev", "[D] Daily Challenge"),
        g->daily_best_score);
  box(c, 932, 118, 198, 38, g->sandbox_mode ? pal.violet : 0x261a44);
  label(c, 944, 142, 13, g->sandbox_mode ? pal.bg : pal.violet, "%s",
        tr(g, "[B] Görev Atölyesi", "[B] Mission Workshop"));

  // 3 sütun x 4 satır (12 görev kartı)
  for (int i = 0; i < LEVELS; i++) {
    const Mission *m = &missions[i];
    int col = i % 3;
    int row = i / 3;
    double x = 62 + col * 362;
    double y = 194 + row * 128;
    bool sel = (!g->endless_mode && !g->daily_mode && i == g->level);
    box(c, x, y, 344, 114, sel ? 0x1a2d4d : pal.bg);
    if (sel)
      box(c, x, y, 6, 114, pal.mint);
    label(c, x + 18, y + 30, 16, sel ? pal.mint : pal.ink, "%d. %s", i + 1,
          g->english ? m->name_en : m->name);
    for (int s = 0; s < 3; s++) {
      bool earned = s < g->best_stars[i];
      draw_star_icon(c, x + 278 + s * 22, y + 24, 7.5,
                     earned ? pal.gold : pal.grid, earned ? 1.0 : 0.9);
    }
    const char *tag = m->well_mu > 0.0 && m->pad_x > 0
                          ? tr(g, "Final", "Finale")
                      : m->well_mu > 0.0       ? tr(g, "Çekim", "Gravity")
                      : m->well_mu < 0.0       ? tr(g, "İtici", "Repulsor")
                      : m->gate_amp > 0.0      ? tr(g, "Asansör", "Elevator")
                      : m->pad_x > 0.0         ? tr(g, "Sekme", "Bounce")
                      : m->target_amp > 0.0    ? tr(g, "Hareketli", "Moving")
                      : m->default_gravity == 1 ? "Mars"
                      : m->default_wind < 0    ? tr(g, "Rüzgar", "Wind")
                      : m->gate_x > 0.0        ? tr(g, "Kapı", "Gate")
                                               : tr(g, "Dünya", "Earth");
    label(c, x + 18, y + 58, 12,
          m->well_mu != 0.0 ? pal.violet : pal.blue,
          tr(g, "%s | %.1f ± %.2f m · %d yıldız",
             "%s | %.1f ± %.2f m · %d stars"),
          tag, m->target, m->radius, m->star_count);
    if (g->cleared[i] && g->best_error[i] >= 0.0)
      label(c, x + 18, y + 92, 12, pal.mint,
            tr(g, "Tamamlandı · En iyi: %.2f m", "Cleared · Best: %.2f m"),
            g->best_error[i]);
    else
      label(c, x + 18, y + 92, 12, sel ? pal.mint : pal.dim, "%s",
            sel ? tr(g, "Seçili (Enter / Tıkla)", "Selected (Enter / Click)")
                : tr(g, "Tıkla veya okla seç", "Click or pick"));
  }
}

static void draw(cairo_t *c, const Game *g) {
  const Mission *m = active_mission(g);
  const Palette pal = active_palette(g);
  box(c, 0, 0, WIDTH, HEIGHT, pal.bg);
  dot(c, 51, 49, 16, pal.mint);
  dot(c, 56, 45, 12, pal.bg);
  dot(c, 62, 38, 4, pal.blue);
  label(c, 84, 58, 28, pal.ink, "%s", tr(g, "Yörünge Lab", "Orbit Lab"));
  if (g->sandbox_mode) {
    label(c, 322, 55, 15, pal.violet, "%s",
          tr(g, "ATÖLYE · ÖZEL", "WORKSHOP · CUSTOM"));
    label(c, 480, 55, 15, pal.ink, "%s",
          g->english ? m->name_en : m->name);
  } else if (g->endless_mode) {
    label(c, 322, 55, 15, pal.cyan,
          tr(g, "SONSUZ · SERİ %d", "ENDLESS · STREAK %d"), g->endless_streak);
    label(c, 494, 55, 14, pal.dim, tr(g, "(En iyi: %d)", "(Best: %d)"),
          g->best_streak);
  } else if (g->daily_mode) {
    label(c, 322, 55, 15, pal.gold, tr(g, "GÜNLÜK #%u", "DAILY #%u"),
          g->daily_date);
    label(c, 494, 55, 14, g->daily_cleared ? pal.mint : pal.dim,
          g->daily_cleared ? tr(g, "Tamamlandı (%d)", "Cleared (%d)")
                           : tr(g, "Meydan Okuma", "Challenge"),
          g->daily_best_score);
  } else {
    label(c, 322, 55, 15, pal.dim, tr(g, "GÖREV %02d/%02d", "MISSION %02d/%02d"),
          g->level + 1, LEVELS);
    label(c, 444, 55, 18, pal.ink, "%s", g->english ? m->name_en : m->name);
  }
  int earned_stars = 0;
  for (int i = 0; i < LEVELS; i++)
    earned_stars += g->best_stars[i];
  label(c, 624, 55, 14, pal.gold,
        tr(g, "%d puan · %d yıldız", "%d pts · %d stars"), g->total_score,
        earned_stars);
  label(c, 804, 55, 13, pal.dim, "%s",
        tr(g, "M Menü · N Sonsuz · D Günlük · B Atölye · Esc",
           "M Menu · N Endless · D Daily · B Workshop · Esc"));
  if (g->menu) {
    draw_menu(c, g, pal);
    return;
  }
  plot(c, g, m, pal);
  stats(c, g, pal);
  box(c, 864, 94, 304, 448, pal.panel);
  label(c, 890, 130, 20, pal.ink, "%s",
        tr(g, "Uçuş kontrolü", "Flight Control"));
  label(c, 890, 160, 14, pal.dim,
        m->target_amp > 0.0
            ? tr(g, "Hareketli hedef: %.1f m", "Moving target: %.1f m")
            : tr(g, "Hedef: %.1f ± %.2f m", "Target: %.1f ± %.2f m"),
        current_target(g), m->radius);
  if (!g->endless_mode && !g->daily_mode && !g->sandbox_mode) {
    for (int s = 0; s < 3; s++) {
      bool earned = s < g->best_stars[g->level];
      draw_star_icon(c, 1088 + s * 22, 124, 8.0, earned ? pal.gold : pal.grid,
                     earned ? 1.0 : 0.9);
    }
  }
  label(c, 890, 206, 15, pal.dim, "%s",
        tr(g, "Açı  (Sol / Sağ)", "Angle  (Left / Right)"));
  label(c, 1068, 207, 22, pal.mint, "%d°", g->angle);
  label(c, 890, 252, 15, pal.dim, "%s",
        tr(g, "Hız  (Yukarı / Aşağı)", "Speed  (Up / Down)"));
  label(c, 1068, 253, 21, pal.mint, "%d m/s", g->speed);
  const char *gname = g->gravity_mode == 1 ? "Mars"
                      : g->gravity_mode == 2 ? tr(g, "Ay", "Moon")
                                             : tr(g, "Dünya", "Earth");
  label(c, 890, 286, 13, pal.dim, "g (G): %.2f (%s)  |  W: %+d m/s",
        gravity_value(g), gname, g->wind_level);
  label(c, 890, 306, 13, g->show_guide ? pal.mint : pal.dim, "%s",
        g->show_guide ? tr(g, "T Kılavuz: Tam eğri", "T Guide: Full curve")
                      : tr(g, "T Kılavuz: Kısa nişan", "T Guide: Short aim"));
  box(c, 890, 318, 250, 1, pal.grid);
  const ParabolaAnalytics pa = game_parabola_analytics(g);
  label(c, 890, 340, 14, pal.dim, "%s",
        m->well_mu != 0.0
            ? tr(g, "Serbest parabol (kuyusuz)", "Base range (no well)")
            : tr(g, "Engelsiz menzil", "Unobstructed Range"));
  label(c, 890, 370, 24, pal.ink, "%.2f m", pa.range_x);
  label(c, 890, 392, 13, pal.blue,
        tr(g, "Tepe: %.2f m  ·  Uçuş: %.2f s", "Peak: %.2f m  ·  Flight: %.2f s"),
        pa.y_peak, pa.t_flight);
  label(c, 890, 411, 12, pal.dim, "%s",
        tr(g, "P: Tekrar · E: CSV · S: Ses · Fare: Sürükle",
           "P: Replay · E: CSV · S: Sound · Mouse: Drag"));
  const char *status_tr[] = {"Hedefe iniş yap.", "Kapsül uçuşta…",
                             "Hedefi kaçırdın.", "Engele çarptın.",
                             "Tam isabet!",      "Tüm görevler tamam!"};
  const char *status_en[] = {"Land on the target.", "Capsule in flight…",
                             "Missed target.",      "Hit obstacle.",
                             "Direct hit!",         "All missions complete!"};
  if (g->state == HIT && g->last_shot_score > 0)
    label(c, 890, 434, 15, pal.mint,
          tr(g, "Tam isabet! +%d p (%d/%d yıldız)",
             "Direct hit! +%d pts (%d/%d stars)"),
          g->last_shot_score, g->stars_collected, m->star_count);
  else
    label(c, 890, 434, 15,
          g->state == BLOCKED || g->state == MISS ? pal.amber : pal.mint, "%s",
          g->english ? status_en[g->state] : status_tr[g->state]);
  const char *action =
      g->state == HIT
          ? (g->endless_mode          ? tr(g, "Yeni görev", "Next random")
             : g->daily_mode          ? tr(g, "Tekrar dene", "Try again")
             : g->sandbox_mode        ? tr(g, "Yeni deneme", "Test again")
             : g->level == LEVELS - 1 ? tr(g, "Bitir", "Finish")
                                      : tr(g, "Sonraki görev", "Next mission"))
      : g->state == COMPLETE ? tr(g, "Yeniden başla", "Restart")
                             : tr(g, "Fırlat", "Launch");
  box(c, 890, 451, 252, 58, g->state == FLIGHT ? pal.dim : pal.mint);
  label(c, 906, 487, 17, pal.bg,
        g->state == FLIGHT ? tr(g, "Uçuş sürüyor", "In flight")
                           : tr(g, "Boşluk   /   %s", "Space   /   %s"),
        action);
}

bool view_paint(void *pixels, int pitch, const Game *g) {
  cairo_surface_t *s = cairo_image_surface_create_for_data(
      pixels, CAIRO_FORMAT_ARGB32, WIDTH, HEIGHT, pitch);
  cairo_t *c = cairo_create(s);
  draw(c, g);
  cairo_surface_flush(s);
  bool ok = cairo_status(c) == CAIRO_STATUS_SUCCESS &&
            cairo_surface_status(s) == CAIRO_STATUS_SUCCESS;
  cairo_destroy(c);
  cairo_surface_destroy(s);
  return ok;
}

#ifndef YORUNGE_MATHOT
bool view_draw(SDL_Renderer *r, SDL_Texture *texture, const Game *g) {
  void *pixels;
  int pitch;
  if (!SDL_LockTexture(texture, NULL, &pixels, &pitch))
    return false;
  bool ok = view_paint(pixels, pitch, g);
  SDL_UnlockTexture(texture);
  if (!ok)
    return SDL_SetError("Çizim başarısız");
  return SDL_SetRenderDrawColor(r, 9, 15, 30, 255) && SDL_RenderClear(r) &&
         SDL_RenderTexture(r, texture, NULL, NULL);
}
#endif
