#ifndef VIEW_H
#define VIEW_H
#include "game.h"
#include <SDL3/SDL.h>
enum { WIDTH = 960, HEIGHT = 600 };
bool view_draw(SDL_Renderer *renderer, const Game *game);
#endif
