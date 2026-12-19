#ifndef VIEW_H
#define VIEW_H
#include "game.h"
#include <SDL3/SDL.h>
enum { WIDTH = 1200, HEIGHT = 760 };
bool view_draw(SDL_Renderer *r, SDL_Texture *texture, const Game *g);
#endif
