#ifndef YORUNGE_SOUND_H
#define YORUNGE_SOUND_H

#include "game.h"
#include <mathot/audio.h>
#include <mathot/audio_dsp.h>
#include <mathot/files.h>
#include <mathot/resources.h>
#include <stdbool.h>

/** @file sound.h
 * @brief mathot MtVfs, MtResources, MtAudio ve MtAudioMixer ile oyun sesleri.
 */

typedef struct {
  MtVfs *vfs;
  MtResources *resources;
  MtAudio *audio;
  MtAudioMixer mixer;
  bool muted;
  bool active;
} Sound;

bool sound_init(Sound *sound, const char *asset_root, MtAudioMode mode);
void sound_collect(Sound *sound);
bool sound_toggle_mute(Sound *sound);
bool sound_play_cue(Sound *sound, const char *cue_path, float volume);
void sound_on_transition(Sound *sound, State before, State after);
void sound_on_star(Sound *sound);
void sound_on_bounce(Sound *sound);
void sound_on_well(Sound *sound);
void sound_on_fanfare(Sound *sound);
void sound_close(Sound *sound);

#endif
