#ifndef YORUNGE_CONTROLS_H
#define YORUNGE_CONTROLS_H
#include "game.h"
#include <SDL3/SDL_keycode.h>
#include <mathot/input.h>

/** @file controls.h
 * @brief Klavye ve oyun kumandası girdilerini sabit fizik adımlarına iletir.
 */

/** @brief Çağıranın tuttuğu saat ve eşleyici. Başlatıldıktan sonra kopyalama.
 */
typedef struct {
  MtInput *input;
  uint64_t last_ns, elapsed_ns;
  unsigned order[MT_INPUT_EVENTS / 2];
  unsigned head, count;
  bool paused;
} Controls;

/** @brief Boş durumu başlangıç zamanı (ns) ile kurar. Başarıda input
 * sahipliğini verir. Hata veya kapanışta mt_input_destroy ile bırak.
 */
MtResult controls_init(Controls *controls, uint64_t start_ns);
/** @brief SDL tuş basışını zaman sırasıyla kuyruğa alır. Zaman başlangıçla
 * aynı saatin nanosaniyesidir. Bilinmeyen tuşlar etkisizdir.
 * Kuyruk veya eşleyici hatasında döngüyü sonlandır.
 */
MtResult controls_key(Controls *controls, SDL_Keycode key, bool repeat,
                      uint64_t time_ns);
/** @brief Pozitif kimlikli oyun kumandasını eşleyiciye bağlar. */
MtResult controls_gamepad_connect(Controls *controls, uint32_t device_id);
/** @brief Bağlı oyun kumandasını eşleyiciden ayırır. */
MtResult controls_gamepad_disconnect(Controls *controls, uint32_t device_id,
                                     uint64_t time_ns);
/** @brief Bağlı oyun kumandasının düğme basışını zaman sırasıyla kuyruğa alır. */
MtResult controls_gamepad(Controls *controls, uint32_t device_id,
                          MtGamepadButton button, uint64_t time_ns);
/** @brief Azalmayan kare zamanına (ns) kadar oyunu ilerletir.
 * Küçültmede zamanı dondurur. Görüntü yenilenmeliyse true döner.
 * İki nesne de çağırana aittir ve çağrı boyunca geçerli olmalıdır.
 */
bool controls_frame(Controls *controls, Game *game, uint64_t now_ns,
                    bool minimized);
#endif
