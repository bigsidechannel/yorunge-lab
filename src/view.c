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
static void plot(cairo_t *c, const Game *g, const Mission *m) {
  box(c, 32, 94, 812, 448, panel);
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
    dot(c, 86 + (i * 137) % 707, 128 + (i * 71) % 323, i % 3 == 0 ? 1.2 : .7,
        0x506788);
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
  dot(c, px, py, 11, bg);
  dot(c, px, py, 8, ink);
  dot(c, px, py, 4, blue);
  label(c, 103, 152, 20, ink, "y = %.4f x² + %.3f x", curvature(g), slope(g));
}
static void stats(cairo_t *c, const Game *g) {
  box(c, 32, 562, 1136, 166, panel);
  label(c, 56, 598, 20, ink, "Deney kaydı");
  int hits = 0;
  double sum = 0;
  for (int i = 0; i < g->count; i++) {
    Trial t = g->trials[i];
    sum += t.error;
    hits += t.result == HIT;
    double h = fmax(3, t.error * 4.5), x = 426 + i * 61;
    box(c, x, 674 - h, 36, h,
        t.result == HIT       ? mint
        : t.result == BLOCKED ? amber
                              : blue);
    label(c, x, 666 - h, 13, ink, "%.2f", t.error);
    label(c, x, 702, 12, dim, "%d°/%d", t.angle, t.speed);
  }
  label(c, 56, 630, 15, dim, "Son %d atış   /   %d isabet", g->count, hits);
  if (g->count)
    label(c, 56, 664, 17, ink, "Ortalama yatay hata: %.2f m", sum / g->count);
  label(c, 56, 702, 14, dim, "Sütun: hata (m)    Alt etiket: açı / hız");
  if (!g->count)
    label(c, 438, 652, 17, dim, "İlk atıştan sonra sonuçlar burada görünecek.");
}
static void draw(cairo_t *c, const Game *g) {
  const Mission *m = &missions[g->level];
  box(c, 0, 0, WIDTH, HEIGHT, bg);
  dot(c, 51, 49, 16, mint);
  dot(c, 56, 45, 12, bg);
  dot(c, 62, 38, 4, blue);
  label(c, 84, 58, 28, ink, "Yörünge Lab");
  label(c, 610, 55, 16, dim, "GÖREV  0%d / 03", g->level + 1);
  label(c, 773, 55, 21, ink, "%s", m->name);
  label(c, 1084, 54, 14, dim, "Esc  Çıkış");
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
