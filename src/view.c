#include "view.h"
#include <cairo.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
typedef struct {
  int bg, panel, grid, ink, dim, mint, amber, blue, gold, cyan;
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

static void draw_star_icon(cairo_t *c, double cx, double cy, double r,
                           int col, double alpha) {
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
  if (g->state == FLIGHT) {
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

  // Hareketli hedef rayı
  if (m->target_amp > 0.0) {
    double rlo = X(m->target - m->target_amp);
    double rhi = X(m->target + m->target_amp);
    color_a(c, pal.mint, 0.28);
    cairo_rectangle(c, rlo, 483, rhi - rlo, 5);
    cairo_fill(c);
  }

  // Zıplama platformu (parlak camgöbeği yaylı yüzey)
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

  // Hedef iniş bölgesi (sabit veya hareketli)
  double tgt = current_target(g);
  double tx = X(tgt);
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
    double gx = X(m->gate_x);
    double y_lo = Y(m->gate_lo);
    double y_hi = Y(m->gate_hi);
    box(c, gx - 4, y_lo, 8, 484 - y_lo, pal.amber);
    box(c, gx - 4, 124, 8, fmax(0.0, y_hi - 124.0), pal.amber);
    color_a(c, pal.mint, 0.25);
    cairo_set_line_width(c, 2.0);
    cairo_move_to(c, gx, y_hi + 2);
    cairo_line_to(c, gx, y_lo - 2);
    cairo_stroke(c);
    label(c, gx + 10, y_hi + 16, 12, pal.amber, "%.1f–%.1f m", m->gate_lo,
          m->gate_hi);
  }

  if (m->star_x > 0.0) {
    double sx = X(m->star_x), sy = Y(m->star_y);
    if (!g->star_collected) {
      color_a(c, pal.gold, 0.22);
      cairo_arc(c, sx, sy, 15, 0, 6.284);
      cairo_fill(c);
      draw_star_icon(c, sx, sy, 10.5, pal.gold, 1.0);
    } else {
      color_a(c, pal.mint, 0.55);
      cairo_set_line_width(c, 1.8);
      cairo_arc(c, sx, sy, 10, 0, 6.284);
      cairo_stroke(c);
      draw_star_icon(c, sx, sy, 5.5, pal.mint, 0.75);
    }
  }

  // Parabol öngörü eğrisi (sekme platformu dahil)
  double end = 0.0, bx = 0.0;
  bool blocked = false;
  predict_trajectory(g, &end, &bx, &blocked);
  (void)blocked;
  Game preview = *g;
  if (bx > 0.0) {
    preview.bounces = 1;
    preview.bounce_x = bx;
    preview.bounce_scale = 0.90;
  } else {
    preview.bounces = 0;
  }
  double preview_end = g->show_guide ? end : fmin(end, range(g) * 0.38);
  cairo_set_line_width(c, 2.2);
  color_a(c, pal.blue, g->show_guide ? 0.90 : 0.65);
  cairo_set_dash(c, (double[]){6, 6}, 2, 0);
  for (int i = 0; i <= 160; i++) {
    double x = preview_end * i / 160.0;
    double y = capsule_altitude(&preview, x);
    if (y < 0.0)
      y = 0.0;
    if (i == 0)
      cairo_move_to(c, X(x), Y(y));
    else
      cairo_line_to(c, X(x), Y(y));
  }
  cairo_stroke(c);
  cairo_set_dash(c, NULL, 0, 0);

  // Fareyle sürükleme nişan vektörü
  if (g->dragging_aim && g->state != FLIGHT) {
    color_a(c, pal.mint, 0.75);
    cairo_set_line_width(c, 2.0);
    cairo_move_to(c, X(0.0), Y(0.0));
    cairo_line_to(c, g->drag_px, g->drag_py);
    cairo_stroke(c);
    cairo_arc(c, g->drag_px, g->drag_py, 7.0, 0, 6.284);
    cairo_stroke(c);
  }

  // Gerçekleşen uçuş izi (sekme dahil)
  color(c, pal.mint);
  cairo_set_line_width(c, 2.6);
  for (int i = 0; i <= 140; i++) {
    double x = g->x * i / 140.0;
    double y = capsule_altitude(g, x);
    if (i == 0)
      cairo_move_to(c, X(x), Y(y));
    else
      cairo_line_to(c, X(x), Y(y));
  }
  cairo_stroke(c);

  double px = X(g->x), py = Y(capsule_altitude(g, g->x));
  draw_capsule(c, g, pal, px, py);
  label(c, 103, 150, 19, pal.ink, "y = %.4f x² + %.3f x", curvature(g),
        slope(g));
  if (g->wind_level != 0)
    label(c, 650, 150, 14, pal.amber,
          g->wind_level > 0 ? tr(g, "Rüzgar → +1 m/s", "Wind → +1 m/s")
                            : tr(g, "Rüzgar ← -1 m/s", "Wind ← -1 m/s"));
}

static void stats(cairo_t *c, const Game *g, Palette pal) {
  box(c, 32, 562, 1136, 166, pal.panel);
  label(c, 56, 594, 20, pal.ink, "%s", tr(g, "Deney kaydı", "Experiment Log"));
  if (g->filter_speed == 0)
    label(c, 232, 594, 14, pal.blue, "%s",
          tr(g, "Filtre: Tüm hızlar (F)", "Filter: All speeds (F)"));
  else
    label(c, 232, 594, 14, pal.mint,
          tr(g, "Filtre: %d m/s (F)", "Filter: %d m/s (F)"), g->filter_speed);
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
        tr(g, "Sütun: hata (m)    Alt etiket: açı / hız",
           "Bar: error (m)    Label: angle / speed"));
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
  label(c, 72, 144, 24, pal.ink, "%s",
        tr(g, "Ana Menü — 8 Görev Kampanyası", "Main Menu — 8 Mission Campaign"));
  int total_stars = 0;
  for (int i = 0; i < LEVELS; i++)
    total_stars += g->best_stars[i];
  label(c, 72, 174, 14, pal.dim,
        tr(g, "Toplam: %d puan · %d/%d ★ · Tıkla veya 1–8 / N Sonsuz · M Dön",
           "Total: %d pts · %d/%d ★ · Click or 1–8 / N Endless · M Back"),
        g->total_score, total_stars, LEVELS * 3);

  // Sonsuz mod butonu (tıklanabilir: 760, 118, 368, 42)
  box(c, 760, 118, 368, 42, g->endless_mode ? pal.mint : 0x1a2d4d);
  label(c, 780, 145, 15, g->endless_mode ? pal.bg : pal.mint,
        tr(g, "[N] Sonsuz Mod  ·  En iyi seri: %d",
           "[N] Endless Mode  ·  Best streak: %d"),
        g->best_streak);

  // 2 sütun x 4 satır görev kartları
  for (int i = 0; i < LEVELS; i++) {
    const Mission *m = &missions[i];
    int col = i % 2;
    int row = i / 2;
    double x = 72 + col * 540;
    double y = 196 + row * 126;
    bool sel = (!g->endless_mode && i == g->level);
    box(c, x, y, 516, 112, sel ? 0x1a2d4d : pal.bg);
    if (sel)
      box(c, x, y, 7, 112, pal.mint);
    label(c, x + 22, y + 32, 18, sel ? pal.mint : pal.ink, "%d. %s", i + 1,
          g->english ? m->name_en : m->name);
    for (int s = 0; s < 3; s++) {
      bool earned = s < g->best_stars[i];
      draw_star_icon(c, x + 432 + s * 26, y + 25, 8.5,
                     earned ? pal.gold : pal.grid, earned ? 1.0 : 0.9);
    }
    const char *tag = m->pad_x > 0          ? tr(g, "Sekme", "Bounce")
                      : m->target_amp > 0   ? tr(g, "Hareketli", "Moving")
                      : m->default_gravity == 1 ? "Mars"
                      : m->default_wind < 0 ? tr(g, "Rüzgar -1", "Wind -1")
                      : m->gate_x > 0       ? tr(g, "Kapı", "Gate")
                                            : tr(g, "Dünya", "Earth");
    label(c, x + 22, y + 60, 13, pal.blue, "%s  |  %s %.1f ± %.2f m", tag,
          tr(g, "Hedef:", "Target:"), m->target, m->radius);
    if (g->cleared[i] && g->best_error[i] >= 0.0)
      label(c, x + 22, y + 92, 13, pal.mint,
            tr(g, "Tamamlandı · En iyi hata: %.2f m",
               "Cleared · Best error: %.2f m"),
            g->best_error[i]);
    else
      label(c, x + 22, y + 92, 13, sel ? pal.mint : pal.dim,
            sel ? tr(g, "Seçili (Enter / Tıkla)", "Selected (Enter / Click)")
                : tr(g, "[%d] Aç", "[%d] Play"),
            i + 1);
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
  if (g->endless_mode) {
    label(c, 326, 55, 15, pal.cyan, tr(g, "SONSUZ · SERİ %d", "ENDLESS · STREAK %d"),
          g->endless_streak);
    label(c, 500, 55, 15, pal.dim, tr(g, "(En iyi: %d)", "(Best: %d)"),
          g->best_streak);
  } else {
    label(c, 326, 55, 15, pal.dim, tr(g, "GÖREV 0%d/0%d", "MISSION 0%d/0%d"),
          g->level + 1, LEVELS);
    label(c, 444, 55, 18, pal.ink, "%s", g->english ? m->name_en : m->name);
  }
  int earned_stars = 0;
  for (int i = 0; i < LEVELS; i++)
    earned_stars += g->best_stars[i];
  label(c, 646, 55, 14, pal.gold, tr(g, "%d puan · ★%d", "%d pts · ★%d"),
        g->total_score, earned_stars);
  label(c, 796, 55, 13, pal.dim, "%s",
        tr(g, "M Menü · N Sonsuz · T Kılavuz · L Dil · Esc",
           "M Menu · N Endless · T Guide · L Lang · Esc"));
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
  if (!g->endless_mode) {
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
        g->show_guide ? tr(g, "T Kılavuz: Tam parabol", "T Guide: Full arc")
                      : tr(g, "T Kılavuz: Kısa nişan", "T Guide: Short aim"));
  box(c, 890, 318, 250, 1, pal.grid);
  const ParabolaAnalytics pa = game_parabola_analytics(g);
  label(c, 890, 340, 14, pal.dim, "%s",
        tr(g, "Engelsiz menzil", "Unobstructed Range"));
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
          tr(g, "Tam isabet! +%d puan%s", "Direct hit! +%d pts%s"),
          g->last_shot_score, g->star_collected ? " ★" : "");
  else
    label(c, 890, 434, 15,
          g->state == BLOCKED || g->state == MISS ? pal.amber : pal.mint, "%s",
          g->english ? status_en[g->state] : status_tr[g->state]);
  const char *action =
      g->state == HIT
          ? (g->endless_mode            ? tr(g, "Yeni görev", "Next random")
             : g->level == LEVELS - 1   ? tr(g, "Bitir", "Finish")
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
