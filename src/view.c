#include "view.h"
#include <cairo.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
typedef struct {
  int bg, panel, grid, ink, dim, mint, amber, blue;
} Palette;
static Palette active_palette(const Game *g) {
  if (g->color_mode == 1) {
    /* Yuksek karsitlik / renk korlugu uyumlu palet (mavi-sari-camgobegi) */
    return (Palette){
        .bg = 0x050811,
        .panel = 0x0e1729,
        .grid = 0x263854,
        .ink = 0xffffff,
        .dim = 0xc5d4ec,
        .mint = 0x00e5ff,
        .amber = 0xffea00,
        .blue = 0x9cb8ff,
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
static void draw_capsule(cairo_t *c, const Game *g, Palette pal, double px,
                         double py) {
  double theta = tangent_angle(g, g->x);
  if (g->state == FLIGHT) {
    for (int i = 1; i <= 5; i++) {
      double bx = g->x - 0.14 * i;
      if (bx < 0)
        break;
      double bpx = X(bx), bpy = Y(altitude(g, bx));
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
  color_a(c, pal.blue, 0.08);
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
  double tx = X(m->target);
  box(c, tx - 40 * m->radius, 480, 80 * m->radius, 9, pal.mint);
  box(c, tx, 438, 2, 42, pal.mint);
  box(c, tx, 438, 21, 12, pal.mint);
  label(c, tx - 24, 428, 14, pal.mint, "%.0f m", m->target);
  if (m->wall != 0.0) {
    double x = X(m->wall), y = Y(m->height);
    box(c, x - 3, y, 6, 484 - y, pal.amber);
    label(c, x - 65, y + 19, 14, pal.amber, "%.1f m", m->height);
  }
  double end = stop_x(g);
  cairo_set_line_width(c, 2.5);
  color(c, pal.blue);
  cairo_set_dash(c, (double[]){6, 6}, 2, 0);
  for (int i = 0; i <= 180; i++) {
    double x = end * i / 180;
    cairo_line_to(c, X(x), Y(altitude(g, x)));
  }
  cairo_stroke(c);
  cairo_set_dash(c, NULL, 0, 0);
  color(c, pal.mint);
  for (int i = 0; i <= 120; i++) {
    double x = g->x * i / 120;
    cairo_line_to(c, X(x), Y(altitude(g, x)));
  }
  cairo_stroke(c);
  double px = X(g->x), py = Y(altitude(g, g->x));
  draw_capsule(c, g, pal, px, py);
  label(c, 103, 152, 20, pal.ink, "y = %.4f x² + %.3f x", curvature(g),
        slope(g));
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
              ? tr(g, "Henüz deney atışı yapılmadı.", "No shots recorded yet.")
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
  label(c, 76, 156, 26, pal.ink, "%s",
        tr(g, "Ana Menü — Görev Seçimi", "Main Menu — Mission Select"));
  label(c, 76, 190, 15, pal.dim, "%s",
        tr(g,
           "1/2/3 veya oklarla seç, Boşluk/Enter başlat. L Dil · C Renk Kipi · "
           "M Dön.",
           "Select with 1/2/3 or arrows, Space/Enter start. L Lang · C Colors "
           "· M Back."));
  for (int i = 0; i < LEVELS; i++) {
    const Mission *m = &missions[i];
    double y = 232 + i * 132;
    bool sel = (i == g->level);
    box(c, 76, y, 1048, 108, sel ? 0x1a2d4d : pal.bg);
    if (sel)
      box(c, 76, y, 8, 108, pal.mint);
    label(c, 106, y + 44, 22, sel ? pal.mint : pal.ink, "%d. %s", i + 1,
          g->english ? m->name_en : m->name);
    if (m->wall > 0)
      label(c, 106, y + 78, 15, pal.dim,
            tr(g,
               "Hedef: %.0f ± %.2f m   |   Engel: x = %.0f m, yükseklik %.1f m",
               "Target: %.0f ± %.2f m   |   Wall: x = %.0f m, height %.1f m"),
            m->target, m->radius, m->wall, m->height);
    else
      label(c, 106, y + 78, 15, pal.dim,
            tr(g, "Hedef: %.0f ± %.2f m   |   Engelsiz ova",
               "Target: %.0f ± %.2f m   |   Open plain"),
            m->target, m->radius);
    if (g->cleared[i] && g->best_error[i] >= 0.0)
      label(c, 740, y + 60, 15, pal.mint,
            tr(g, "Tamamlandı (En iyi: %.2f m)", "Cleared (Best: %.2f m)"),
            g->best_error[i]);
    else
      label(c, 920, y + 60, 15, sel ? pal.mint : pal.dim,
            sel ? tr(g, "Seçili (Enter)", "Selected (Enter)")
                : tr(g, "[%d] Aç", "[%d] Open"),
            i + 1);
  }
}
static void draw(cairo_t *c, const Game *g) {
  const Mission *m = &missions[g->level];
  const Palette pal = active_palette(g);
  box(c, 0, 0, WIDTH, HEIGHT, pal.bg);
  dot(c, 51, 49, 16, pal.mint);
  dot(c, 56, 45, 12, pal.bg);
  dot(c, 62, 38, 4, pal.blue);
  label(c, 84, 58, 28, pal.ink, "%s", tr(g, "Yörünge Lab", "Orbit Lab"));
  label(c, 420, 55, 16, pal.dim,
        tr(g, "GÖREV 0%d/03", "MISSION 0%d/03"), g->level + 1);
  label(c, 560, 55, 20, pal.ink, "%s", g->english ? m->name_en : m->name);
  label(c, 760, 54, 13, pal.dim, "%s",
        tr(g, "M Menü · R Sıfırla · L TR/EN · C Renk · Esc Çıkış",
           "M Menu · R Reset · L TR/EN · C Color · Esc Quit"));
  if (g->menu) {
    draw_menu(c, g, pal);
    return;
  }
  plot(c, g, m, pal);
  stats(c, g, pal);
  box(c, 864, 94, 304, 448, pal.panel);
  label(c, 890, 133, 20, pal.ink, "%s",
        tr(g, "Uçuş kontrolü", "Flight Control"));
  label(c, 890, 169, 15, pal.dim,
        tr(g, "Hedef: %.0f ± %.2f m", "Target: %.0f ± %.2f m"), m->target,
        m->radius);
  label(c, 890, 220, 16, pal.dim, "%s",
        tr(g, "Açı  (Sol / Sağ)", "Angle  (Left / Right)"));
  label(c, 1068, 221, 23, pal.mint, "%d°", g->angle);
  label(c, 890, 272, 16, pal.dim, "%s",
        tr(g, "Hız  (Yukarı / Aşağı)", "Speed  (Up / Down)"));
  label(c, 1068, 273, 21, pal.mint, "%d m/s", g->speed);
  const char *gname = g->gravity_mode == 1 ? "Mars"
                      : g->gravity_mode == 2 ? tr(g, "Ay", "Moon")
                                             : tr(g, "Dünya", "Earth");
  label(c, 890, 304, 14, pal.dim, "g (G): %.2f (%s)  |  W: %+d m/s",
        gravity_value(g), gname, g->wind_level);
  box(c, 890, 318, 250, 1, pal.grid);
  const ParabolaAnalytics pa = game_parabola_analytics(g);
  label(c, 890, 340, 15, pal.dim, "%s",
        tr(g, "Engelsiz menzil", "Unobstructed Range"));
  label(c, 890, 371, 25, pal.ink, "%.2f m", pa.range_x);
  label(c, 890, 392, 13, pal.blue,
        tr(g, "Tepe: %.2f m  ·  Uçuş: %.2f s", "Peak: %.2f m  ·  Flight: %.2f s"),
        pa.y_peak, pa.t_flight);
  label(c, 890, 411, 12, pal.dim, "%s",
        tr(g, "P: Tekrar · E: CSV · S: Ses",
           "P: Replay · E: CSV · S: Sound"));
  const char *status_tr[] = {"Hedefe iniş yap.", "Kapsül uçuşta…",
                             "Hedefi kaçırdın.", "Engele çarptın.",
                             "Tam isabet!",      "Tüm görevler tamam!"};
  const char *status_en[] = {"Land on the target.", "Capsule in flight…",
                             "Missed target.",      "Hit the wall.",
                             "Direct hit!",         "All missions complete!"};
  label(c, 890, 434, 16,
        g->state == BLOCKED || g->state == MISS ? pal.amber : pal.mint, "%s",
        g->english ? status_en[g->state] : status_tr[g->state]);
  const char *action =
      g->state == HIT
          ? (g->level == LEVELS - 1 ? tr(g, "Bitir", "Finish")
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
