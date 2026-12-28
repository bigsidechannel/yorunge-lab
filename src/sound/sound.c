#include "sound.h"
#include <stddef.h>

bool sound_init(Sound *s, const char *asset_root, MtAudioMode mode) {
  if (!s)
    return false;
  *s = (Sound){0};
  if (!asset_root || !asset_root[0])
    return mode == MT_AUDIO_DEVICE;
  if (mt_vfs_open(asset_root, &s->vfs) != MT_SUCCESS ||
      mt_resources_create(s->vfs, &s->resources) != MT_SUCCESS ||
      mt_audio_create(s->resources, mode, &s->audio) != MT_SUCCESS) {
    sound_close(s);
    return mode == MT_AUDIO_DEVICE;
  }
  s->active = true;
  return true;
}

void sound_collect(Sound *s) {
  if (s && s->audio)
    mt_audio_collect(s->audio);
}

bool sound_toggle_mute(Sound *s) {
  if (!s)
    return false;
  s->muted = !s->muted;
  return s->muted;
}

bool sound_play_cue(Sound *s, const char *cue_path, float volume) {
  if (!s || !s->active || !s->audio || !s->resources || s->muted || !cue_path)
    return false;
  MtAsset asset = {0};
  if (mt_asset_acquire(s->resources, cue_path, MT_ASSET_BYTES, &asset) !=
      MT_SUCCESS)
    return false;
  MtVoice voice = {0};
  const MtResult res =
      mt_audio_play(s->audio, asset, (MtPlayback){volume, false}, &voice);
  (void)mt_asset_release(s->resources, asset);
  return res == MT_SUCCESS;
}

void sound_on_transition(Sound *s, State before, State after) {
  if (!s || !s->active || before == after)
    return;
  if (after == FLIGHT)
    (void)sound_play_cue(s, "audio/launch.wav", 0.55f);
  else if (after == HIT || after == COMPLETE)
    (void)sound_play_cue(s, "audio/hit.wav", 0.65f);
  else if (after == BLOCKED)
    (void)sound_play_cue(s, "audio/block.wav", 0.65f);
  else if (after == MISS)
    (void)sound_play_cue(s, "audio/miss.wav", 0.50f);
}

void sound_on_star(Sound *s) {
  if (s && s->active)
    (void)sound_play_cue(s, "audio/star.wav", 0.60f);
}

void sound_on_bounce(Sound *s) {
  if (s && s->active)
    (void)sound_play_cue(s, "audio/bounce.wav", 0.62f);
}

void sound_close(Sound *s) {
  if (!s)
    return;
  mt_audio_destroy(s->audio);
  mt_resources_destroy(s->resources);
  mt_vfs_close(s->vfs);
  *s = (Sound){0};
}
