/** @file view.h
 * @brief Prototipin SDL çizim arayüzü.
 */
#ifndef VIEW_H
#define VIEW_H
#include "game.h"
#include <SDL3/SDL.h>
enum { WIDTH = 1200, HEIGHT = 760 };
/** @brief Geçerli oyun durumunu çizer. Kareyi sunma işi çağırana aittir.
 * @param r Uygulamaya ait SDL çizicisi.
 * @param texture Çizici için oluşturulmuş, WIDTH × HEIGHT boyutlu ARGB8888 doku.
 * @param g Salt okunur oyun durumu.
 * @return Başarıda true, hatada false. Ayrıntı için SDL_GetError çağrılır.
 */
bool view_draw(SDL_Renderer *r, SDL_Texture *texture, const Game *g);
#endif
