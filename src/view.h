/** @file view.h
 * @brief Paylaşılan Cairo sahnesi ve prototip sunumu.
 */
#ifndef VIEW_H
#define VIEW_H
#include "game.h"
#include <SDL3/SDL.h>
enum { WIDTH = 1200, HEIGHT = 760 };
/** @brief Oyunu opak ARGB8888 biçiminde çağıranın tamponuna çizer.
 * pixels en az HEIGHT satırlık bellektir. pitch bayt cinsinden satır
 * aralığıdır ve en az WIDTH × 4 olmalıdır. Bellek ve oyun durumu yalnız
 * çağrı süresince ödünçtür. Cairo hatasında false ve kısmi çıktı döner.
 */
bool view_paint(void *pixels, int pitch, const Game *g);
#ifndef YORUNGE_MATHOT
/** @brief Geçerli oyun durumunu çizer. Kareyi sunma işi çağırana aittir.
 * @param r Uygulamaya ait SDL çizicisi.
 * @param texture Çizici için oluşturulmuş, WIDTH × HEIGHT boyutlu ARGB8888
 * doku.
 * @param g Salt okunur oyun durumu.
 * @return Başarıda true, hatada false. Ayrıntı için SDL_GetError çağrılır.
 */
bool view_draw(SDL_Renderer *r, SDL_Texture *texture, const Game *g);
#endif
#endif
