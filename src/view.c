#include "view.h"
#include <cairo.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
enum {
  bg = 0x090f1e,
  panel = 0x121e34,
  grid = 0x22334d,
  ink = 0xf1f6ff,
  dim = 0xa3b5d2,
  mint = 0x60efc6,
  amber = 0xffb670,
  blue = 0x83a4ff
};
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
static void draw_capsule(cairo_t *c, const Game *g, double px, double py) {
  double theta = tangent_angle(g, g->x);
  if (g->state == FLIGHT) {
    /* Parabol arkasinda kisa itici parcacik izi */
    for (int i = 1; i <= 5; i++) {
      double bx = g->x - 0.14 * i;
      if (bx < 0)
        break;
      double bpx = X(bx), bpy = Y(altitude(g, bx));
      color_a(c, i <= 2 ? amber : blue, 0.55 - 0.09 * i);
      cairo_arc(c, bpx, bpy, 4.2 - 0.5 * i, 0, 6.284);
      cairo_fill(c);
    }
  } else if (g->state == HIT || g->state == BLOCKED || g->state == MISS) {
    /* Temas aninda kisa kivilcim halkasi */
    int spark = g->state == HIT ? mint : g->state == BLOCKED ? amber : blue;
    color_a(c, spark, 0.45);
    cairo_set_line_width(c, 2.0);
    cairo_arc(c, px, py, 16, 0, 6.284);
    cairo_stroke(c);
  }
  cairo_save(c);
  cairo_translate(c, px, py);
  cairo_rotate(c, -theta);
  if (g->state == FLIGHT) {
    color(c, amber);
    cairo_move_to(c, -11, -3.5);
    cairo_line_to(c, -20, 0);
    cairo_line_to(c, -11, 3.5);
    cairo_close_path(c);
    cairo_fill(c);
  }
  /* Kuyruk kanatlari */
  color(c, blue);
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
  /* Kapsul govdesi ve burun konisi */
  color(c, ink);
  cairo_move_to(c, 13, 0);
  cairo_line_to(c, 4, -5.5);
  cairo_line_to(c, -10, -5);
  cairo_line_to(c, -10, 5);
  cairo_line_to(c, 4, 5.5);
  cairo_close_path(c);
  cairo_fill(c);
  /* Kokpit penceresi */
  dot(c, 2, 0, 2.8, bg);
  dot(c, 2.5, 0, 1.6, mint);
  cairo_restore(c);
}
static void plot(cairo_t *c, const Game *g, const Mission *m) {
  box(c, 32, 94, 812, 448, panel);
  /* Yumusak uzay gezegeni ve yorunge halkasi (eksen/hedef/denklemi ortmez) */
  color_a(c, blue, 0.08);
  cairo_arc(c, 710, 210, 56, 0, 6.284);
  cairo_fill(c);
  color_a(c, mint, 0.10);
  cairo_set_line_width(c, 1.5);
  cairo_arc(c, 710, 210, 74, -0.5, 2.6);
  cairo_stroke(c);
  for (int i = 0; i <= 18; i++) {
    box(c, X(i), 124, 1, 360, grid);
    if (i % 2 == 0)
      label(c, X(i) - 6, 508, 13, dim, "%d", i);
  }
  for (int i = 0; i <= 9; i++) {
    box(c, 82, Y(i), 720, 1, grid);
    if (i % 2 == 0)
      label(c, 56, Y(i) + 5, 13, dim, "%d", i);
  }
  label(c, 48, 119, 13, dim, "y (m)");
  label(c, 771, 530, 13, dim, "x (m)");
  for (int i = 1; i < 72; i++)
    dot(c, 86 + (i * 137) % 707, 128 + (i * 71) % 323, i % 3 == 0 ? 1.3 : .7,
        i % 5 == 0 ? 0x6f89b0 : 0x506788);
  box(c, 82, 484, 720, 2, dim);
  double tx = X(m->target);
  box(c, tx - 40 * m->radius, 480, 80 * m->radius, 9, mint);
  box(c, tx, 438, 2, 42, mint);
  box(c, tx, 438, 21, 12, mint);
  label(c, tx - 24, 428, 14, mint, "%.0f m", m->target);
  if (m->wall != 0.0) {
    double x = X(m->wall), y = Y(m->height);
    box(c, x - 3, y, 6, 484 - y, amber);
    label(c, x - 65, y + 19, 14, amber, "%.1f m", m->height);
  }
  double end = stop_x(g);
  cairo_set_line_width(c, 2.5);
  color(c, blue);
  cairo_set_dash(c, (double[]){6, 6}, 2, 0);
  for (int i = 0; i <= 180; i++) {
    double x = end * i / 180;
    cairo_line_to(c, X(x), Y(altitude(g, x)));
  }
  cairo_stroke(c);
  cairo_set_dash(c, NULL, 0, 0);
  color(c, mint);
  for (int i = 0; i <= 120; i++) {
    double x = g->x * i / 120;
    cairo_line_to(c, X(x), Y(altitude(g, x)));
  }
  cairo_stroke(c);
  double px = X(g->x), py = Y(altitude(g, g->x));
  draw_capsule(c, g, px, py);
  label(c, 103, 152, 20, ink, "y = %.4f x² + %.3f x", curvature(g), slope(g));
}
static void stats(cairo_t *c, const Game *g) {
  box(c, 32, 562, 1136, 166, panel);
  label(c, 56, 594, 20, ink, "Deney kaydı");
  if (g->filter_speed == 0)
    label(c, 214, 594, 14, blue, "Filtre: Tüm hızlar (F)");
  else
    label(c, 214, 594, 14, mint, "Filtre: %d m/s (F)", g->filter_speed);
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
        t.result == HIT       ? mint
        : t.result == BLOCKED ? amber
                              : blue);
    label(c, x, 666 - h, 13, ink, "%.2f", t.error);
    label(c, x, 702, 12, dim, "%d°/%d", t.angle, t.speed);
  }
  label(c, 56, 628, 15, dim, "Örneklem: %d atış   /   %d isabet", st.count,
        st.hits);
  if (st.count > 0)
    label(c, 56, 662, 17, ink, "Ortalama mutlak hata: %.2f m", st.mean_error);
  else
    label(c, 56, 662, 15, amber,
          g->filter_speed == 0 ? "Henüz deney atışı yapılmadı."
                               : "Seçilen %d m/s hızında atış yok.",
          g->filter_speed);
  label(c, 56, 702, 14, dim, "Sütun: hata (m)    Alt etiket: açı / hız");
  if (st.count == 0)
    label(c, 438, 652, 17, dim,
          g->filter_speed == 0
              ? "İlk atıştan sonra sonuçlar burada görünecek."
              : "F ile filtreyi değiştir veya bu hızda yeni atış yap.");
}
static void draw_menu(cairo_t *c, const Game *g) {
  box(c, 32, 94, 1136, 634, panel);
  label(c, 76, 156, 26, ink, "Ana Menü — Görev Seçimi");
  label(c, 76, 190, 15, dim,
        "1 / 2 / 3 veya ok tuşlarıyla görev seç, Boşluk / Enter ile başlat. "
        "M ile oyuna dön.");
  for (int i = 0; i < LEVELS; i++) {
    const Mission *m = &missions[i];
    double y = 232 + i * 132;
    bool sel = (i == g->level);
    box(c, 76, y, 1048, 108, sel ? 0x1a2d4d : bg);
    if (sel)
      box(c, 76, y, 8, 108, mint);
    label(c, 106, y + 44, 22, sel ? mint : ink, "%d. %s", i + 1, m->name);
    if (m->wall > 0)
      label(c, 106, y + 78, 15, dim,
            "Hedef: %.0f ± %.2f m   |   Engel: x = %.0f m, yükseklik %.1f m",
            m->target, m->radius, m->wall, m->height);
    else
      label(c, 106, y + 78, 15, dim, "Hedef: %.0f ± %.2f m   |   Engelsiz ova",
            m->target, m->radius);
    label(c, 920, y + 60, 15, sel ? mint : dim,
          sel ? "Seçili (Enter)" : "[%d] Aç", i + 1);
  }
}
static void draw(cairo_t *c, const Game *g) {
  const Mission *m = &missions[g->level];
  box(c, 0, 0, WIDTH, HEIGHT, bg);
  dot(c, 51, 49, 16, mint);
  dot(c, 56, 45, 12, bg);
  dot(c, 62, 38, 4, blue);
  label(c, 84, 58, 28, ink, "Yörünge Lab");
  label(c, 500, 55, 16, dim, "GÖREV  0%d / 03", g->level + 1);
  label(c, 650, 55, 21, ink, "%s", m->name);
  label(c, 864, 54, 14, dim, "M Menü  ·  R Sıfırla  ·  Esc Çıkış");
  if (g->menu) {
    draw_menu(c, g);
    return;
  }
  plot(c, g, m);
  stats(c, g);
  box(c, 864, 94, 304, 448, panel);
  label(c, 890, 133, 20, ink, "Uçuş kontrolü");
  label(c, 890, 169, 15, dim, "Hedef: %.0f ± %.2f m", m->target, m->radius);
  label(c, 890, 220, 16, dim, "Açı  (Sol / Sağ)");
  label(c, 1048, 221, 23, mint, "%d°", g->angle);
  label(c, 890, 272, 16, dim, "Hız  (Yukarı / Aşağı)");
  label(c, 1048, 273, 21, mint, "%d m/s", g->speed);
  box(c, 890, 300, 250, 1, grid);
  label(c, 890, 332, 15, dim, "Engelsiz menzil");
  label(c, 890, 369, 26, ink, "%.2f m", range(g));
  const char *status[] = {"Hedefe iniş yap.", "Kapsül uçuşta…",
                          "Hedefi kaçırdın.", "Engele çarptın.",
                          "Tam isabet!",      "Tüm görevler tamam!"};
  label(c, 890, 415, 17, g->state == BLOCKED || g->state == MISS ? amber : mint,
        "%s", status[g->state]);
  const char *action =
      g->state == HIT ? (g->level == LEVELS - 1 ? "Bitir" : "Sonraki görev")
      : g->state == COMPLETE ? "Yeniden başla"
                             : "Fırlat";
  box(c, 890, 451, 252, 58, g->state == FLIGHT ? dim : mint);
  label(c, 906, 487, 17, bg,
        g->state == FLIGHT ? "Uçuş sürüyor" : "Boşluk   /   %s", action);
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
