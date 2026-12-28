#ifndef YORUNGE_CONTROLS_H
#define YORUNGE_CONTROLS_H
#include "game.h"
#include <SDL3/SDL_keycode.h>
#include <mathot/input.h>
#include <mathot/net_replay.h>

/** @file controls.h
 * @brief Klavye, oyun kumandası ve MtReplayLog tekrar kaydını sabit fizik
 * adımlarına iletir.
 */

typedef struct {
  MtInput *input;
  MtReplayLog replay;
  uint64_t last_ns, elapsed_ns;
  unsigned order[MT_INPUT_EVENTS / 2];
  unsigned head, count;
  bool paused;
} Controls;

MtResult controls_init(Controls *controls, uint64_t start_ns);
/** @brief Eşleyici ve tekrar günlüğü belleğini bırakır. */
void controls_shutdown(Controls *controls);
MtResult controls_key(Controls *controls, SDL_Keycode key, bool repeat,
                      uint64_t time_ns);
MtResult controls_gamepad_connect(Controls *controls, uint32_t device_id);
MtResult controls_gamepad_disconnect(Controls *controls, uint32_t device_id,
                                     uint64_t time_ns);
MtResult controls_gamepad(Controls *controls, uint32_t device_id,
                          MtGamepadButton button, uint64_t time_ns);
bool controls_frame(Controls *controls, Game *game, uint64_t now_ns,
                    bool minimized);
/** @brief Kaydedilen deterministik girdi günlüğünü sürümlü dosyaya yazar. */
bool controls_save_replay(const Controls *controls, const char *path);
/** @brief Kayıtlı girdi günlüğünü dosyadan okuyup baştan deterministik oynatır. */
bool controls_replay_file(const char *path, Game *out_game, size_t *out_events);
#endif
