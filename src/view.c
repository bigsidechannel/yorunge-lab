#include "view.h"
static void color(SDL_Renderer *r, Uint32 rgb) {
  SDL_SetRenderDrawColor(r, (Uint8)(rgb >> 16), (Uint8)(rgb >> 8), (Uint8)rgb,
                         255);
}
static void box(SDL_Renderer *r, float x, float y, float w, float h,
                Uint32 rgb) {
  color(r, rgb);
  SDL_RenderFillRect(r, &(SDL_FRect){x, y, w, h});
}
static void label(SDL_Renderer *r, float x, float y, float scale, Uint32 rgb,
                  const char *s) {
  color(r, rgb);
  SDL_SetRenderScale(r, scale, scale);
  SDL_RenderDebugText(r, x / scale, y / scale, s);
  SDL_SetRenderScale(r, 1, 1);
}
bool view_draw(SDL_Renderer *r, const Game *game) {
  enum {
    mint = 0x52e4bf,
    white = 0xe5efff,
    muted = 0x9aafca,
    axis = 0x607997,
    line = 0x283952
  };
  color(r, 0x0b1221);
  if (!SDL_RenderClear(r))
    return false;
  box(r, 32, 92, 608, 460, 0x121e32);
  label(r, 32, 36, 3, white, "Koordinat");
  label(r, 678, 42, 2, mint, "MATEMATIK / 01");
  char buf[32];
  for (int i = -LIMIT_X; i <= LIMIT_X; i++) {
    float x = 336 + 44 * (float)i;
    box(r, x, 124, 1, 396, i ? line : axis);
    SDL_snprintf(buf, sizeof buf, "%d", i);
    label(r, x - (i < 0 ? 8 : 4), 332, 1, muted, buf);
  }
  for (int i = -LIMIT_Y; i <= LIMIT_Y; i++) {
    float y = 322 - 44 * (float)i;
    box(r, 50, y, 572, 1, i ? line : axis);
    if (i) {
      SDL_snprintf(buf, sizeof buf, "%2d", i);
      label(r, 312, y - 4, 1, muted, buf);
    }
  }
  label(r, 608, 298, 2, white, "x");
  label(r, 348, 110, 2, white, "y");
  float px = 336 + 44 * (float)game->player.x,
        py = 322 - 44 * (float)game->player.y;
  box(r, px - 9, py - 9, 19, 19, mint);
  box(r, px - 4, py - 4, 9, 9, 0x121e32);
  Point goal = game_target(game);
  SDL_snprintf(buf, sizeof buf, "HEDEF  /  %02d", game->level + 1);
  label(r, 678, 124, 2, muted, buf);
  SDL_snprintf(buf, sizeof buf, "(%d, %d)", goal.x, goal.y);
  label(r, 678, 166, 4, white, buf);
  box(r, 678, 230, 242, 1, line);
  label(r, 678, 264, 2, muted, "KONUMUN");
  SDL_snprintf(buf, sizeof buf, "(%d, %d)", game->player.x, game->player.y);
  label(r, 678, 302, 4, mint, buf);
  bool won = game_solved(game);
  label(r, 678, 406, 2, won ? mint : white, won ? "Tam isabet!" : "Hedefe git");
  label(r, 678, 458, 2, muted, won ? "Enter  Sonraki" : "Oklar  Hareket");
  label(r, 678, 492, 2, muted, "R      Yenile");
  label(r, 678, 526, 2, muted, "Esc    Kapat");
  return true;
}
