#ifndef YORUNGE_DISPLAY_H
#define YORUNGE_DISPLAY_H
#include "view.h"
#include <mathot/mathot.h>

/** @file display.h
 * @brief Oyun sahnesini mathot üzerinden Vulkan penceresine sunar.
 */

/** @brief Ana iş parçacığına ait pencere, çizici, piksel tamponu ve doku. */
typedef struct {
  MtWindow *window;
  MtRenderer *renderer;
  MtTexture texture;
  uint8_t *pixels;
  unsigned width, height;
} Display;

/** @brief Yeni pencereyi ve çiziciyi başlatır. Geçerli ve boş d gereklidir.
 * Hata dahil her çıkışta display_close çağır. Sonuç motor hata kodudur.
 */
MtResult display_open(Display *d);
/** @brief Kısmen veya tamamen açılmış nesneyi bırakır ve sıfırlar. */
void display_close(Display *d);
/** @brief Çağrıda ödünç alınan oyun durumunu çizer ve GPU'ya kopyalar.
 * Hata önceki dokuyu korur. Açık pencere ve geçerli oyun gerekir.
 */
MtResult display_update(Display *d, const Game *game);
/** @brief Tek pencerenin ödünç olayını işler. Yeniden sunum gerekirse true
 * döner. */
bool display_event(Display *d, const SDL_Event *event);
/** @brief Son dokuyu en boy oranını koruyarak sunar. Geçerli d ve retry
 * gerekir. Başarıda yüzey değiştiyse veya sunum atlandıysa retry true olur.
 * capture NULL değilse başarıda sahipliği çağırana geçen GPU görüntüsünü
 * alır. mt_image_free ile bırak. Motor hatasında döngüyü sonlandır.
 */
MtResult display_present(Display *d, bool *retry, MtImage *capture);
#endif
