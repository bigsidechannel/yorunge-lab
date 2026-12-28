#ifndef YORUNGE_DISPLAY_H
#define YORUNGE_DISPLAY_H
#include "view.h"
#include <mathot/mathot.h>

/** @file display.h
 * @brief Oyun sahnesini, GPU parçacıklarını ve kamera sarsıntısını mathot
 * üzerinden Vulkan penceresine sunar.
 */

enum { DISPLAY_MAX_PARTICLES = 192 };

/** @brief Ana iş parçacığına ait pencere, çizici, dokular ve FX durumu. */
typedef struct {
  MtWindow *window;
  MtRenderer *renderer;
  MtTexture texture;
  MtTexture glow_texture;
  MtParticlePool2 *particles;
  MtCameraRig2 cam_rig;
  MtColor particle_tint;
  uint8_t *pixels;
  unsigned width, height;
} Display;

/** @brief Yeni pencereyi, çiziciyi, parçacık havuzunu ve kamera kontrolörünü
 * başlatır. Hata dahil her çıkışta display_close çağır.
 */
MtResult display_open(Display *d);
/** @brief Kısmen veya tamamen açılmış nesneyi bırakır ve sıfırlar. */
void display_close(Display *d);
/** @brief Çağrıda ödünç alınan oyun durumunu çizer ve GPU'ya kopyalar.
 * Hata önceki dokuyu korur. Açık pencere ve geçerli oyun gerekir.
 */
MtResult display_update(Display *d, const Game *game);
/** @brief Uçuş/yıldız/çarpışma/isabet olaylarına göre mathot parçacıklarını ve
 * kamera sarsıntısını ilerletir. Canlı efekt sürüyorsa true döner.
 */
bool display_fx_step(Display *d, const Game *game, State prev_state,
                     bool prev_star, int prev_bounces, uint64_t dt_ns);
/** @brief Pencere koordinatını letterbox oranıyla 1200x720 tuvaline çevirir. */
bool display_window_to_canvas(const Display *d, SDL_WindowID win_id, float wx,
                              float wy, double *out_px, double *out_py);
/** @brief Tek pencerenin ödünç olayını işler. Yeniden sunum gerekirse true
 * döner. */
bool display_event(Display *d, const SDL_Event *event);
/** @brief Son dokuyu ve etkin GPU parçacıklarını en boy oranını koruyarak
 * sunar. capture NULL değilse sahipliği çağırana geçen GPU görüntüsünü alır.
 */
MtResult display_present(Display *d, bool *retry, MtImage *capture);
#endif
