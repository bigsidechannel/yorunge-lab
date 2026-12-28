#ifndef YORUNGE_SOUND_H
#define YORUNGE_SOUND_H

#include "game.h"
#include <mathot/audio.h>
#include <mathot/files.h>
#include <mathot/resources.h>
#include <stdbool.h>

/** @file sound.h
 * @brief mathot MtVfs, MtResources ve MtAudio ile oyun ses efektlerini yönetir.
 */

/** @brief Ses motoru ve varlık deposu sahipliği. Başlatıldıktan sonra kopyalama. */
typedef struct {
  MtVfs *vfs;
  MtResources *resources;
  MtAudio *audio;
  bool muted;
  bool active;
} Sound;

/** @brief Verilen varlık klasöründe ses motorunu kurar.
 * MT_AUDIO_DEVICE kipinde aygıt ya da klasör yoksa oyun sessiz devam eder ve
 * active=false olur. MT_AUDIO_OFFLINE kipinde hatada false döner.
 */
bool sound_init(Sound *sound, const char *asset_root, MtAudioMode mode);

/** @brief Doğal olarak biten ses oynatımlarını temizler. */
void sound_collect(Sound *sound);

/** @brief Sessiz kipini açar veya kapatır; yeni durumu döndürür. */
bool sound_toggle_mute(Sound *sound);

/** @brief Tek bir WAV varlığını oynatır; başarısızsa sessizce false döner. */
bool sound_play_cue(Sound *sound, const char *cue_path, float volume);

/** @brief Oyun durumu değişiminde uygun ses efektini tetikler. */
void sound_on_transition(Sound *sound, State before, State after);
/** @brief Bonus enerji yıldızı toplandığında parıltı sesini çalar. */
void sound_on_star(Sound *sound);
/** @brief Zıplama platformundan sekme sesini çalar. */
void sound_on_bounce(Sound *sound);

/** @brief Tüm ses kaynaklarını ters sahiplik sırasıyla bırakır. */
void sound_close(Sound *sound);

#endif
