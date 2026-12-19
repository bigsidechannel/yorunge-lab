#include "display.h"
#include <math.h>
#include <stdlib.h>

MtResult display_open(Display *d) {
  MtResult result = mt_window_create(
      (MtWindowConfig){"Yörünge Lab", WIDTH, HEIGHT}, &d->window);
  if (result != MT_SUCCESS)
    return result;
  result = mt_renderer_create(d->window, &d->renderer);
  if (result != MT_SUCCESS)
    return result;
  d->width = WIDTH;
  d->height = HEIGHT;
  d->pixels = malloc((size_t)WIDTH * HEIGHT * 4);
  return d->pixels ? MT_SUCCESS : MT_ERROR_OUT_OF_MEMORY;
}

void display_close(Display *d) {
  if (d->texture.id)
    mt_texture_release(d->renderer, d->texture);
  mt_renderer_destroy(d->renderer);
  mt_window_destroy(d->window);
  free(d->pixels);
  *d = (Display){0};
}

MtResult display_update(Display *d, const Game *game) {
  if (!view_paint(d->pixels, WIDTH * 4, game))
    return MT_ERROR_INTERNAL;
  // Cairo yerel bayt sırasıyla 0xAARRGGBB yazar. Zemin bütünüyle opaktır.
  const uint32_t *argb = (const uint32_t *)d->pixels;
  for (size_t i = 0; i < (size_t)WIDTH * HEIGHT; ++i) {
    uint32_t value = argb[i];
    d->pixels[4 * i] = (uint8_t)(value >> 16);
    d->pixels[4 * i + 1] = (uint8_t)(value >> 8);
    d->pixels[4 * i + 2] = (uint8_t)value;
    d->pixels[4 * i + 3] = (uint8_t)(value >> 24);
  }
  MtTexture next;
  MtResult result = mt_texture_create(
      d->renderer, (MtImage){WIDTH, HEIGHT, d->pixels}, &next);
  if (result != MT_SUCCESS)
    return result;
  if (d->texture.id)
    mt_texture_release(d->renderer, d->texture);
  d->texture = next;
  return MT_SUCCESS;
}

MtResult display_present(Display *d, bool *retry, MtImage *capture) {
  float scale =
      fminf((float)d->width / (float)WIDTH, (float)d->height / (float)HEIGHT);
  MtSprite scene = {
      .texture = d->texture, .size = {WIDTH, HEIGHT}, .tint = {1, 1, 1, 1}};
  MtRenderer *r = d->renderer;
  MtResult result =
      mt_renderer_sprites(r, (MtCamera2){.zoom = scale}, &scene, 1);
  if (result != MT_SUCCESS)
    return result;
  uint64_t before = mt_renderer_stats(r).frames;
  // sRGB #090f1e, çizicinin beklediği doğrusal bileşenler.
  const MtColor bg = {0.002732f, 0.004777f, 0.012983f, 1};
  result = capture ? mt_renderer_capture(r, bg, capture)
                   : mt_renderer_present(r, bg);
  if (result != MT_SUCCESS)
    return result;
  MtFrameStats stats = mt_renderer_stats(r);
  *retry = stats.frames == before || stats.width != d->width ||
           stats.height != d->height;
  if (stats.width && stats.height) {
    d->width = stats.width;
    d->height = stats.height;
  }
  return MT_SUCCESS;
}

bool display_event(Display *d, const SDL_Event *event) {
  if (event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED &&
      event->window.data1 > 0 && event->window.data2 > 0) {
    d->width = (unsigned)event->window.data1;
    d->height = (unsigned)event->window.data2;
    return true;
  }
  return event->type == SDL_EVENT_WINDOW_EXPOSED ||
         event->type == SDL_EVENT_WINDOW_RESTORED;
}
