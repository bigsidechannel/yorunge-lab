#include "sound.h"
#include <stddef.h>

bool sound_init(Sound *s, const char *asset_root, MtAudioMode mode) {
  if (!s)
    return false;
  *s = (Sound){
      .mixer = {.master = 1.0f, .music = 0.7f, .sfx = 0.9f, .voice = 1.0f}};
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
  s->mixer.muted = s->muted;
  return s->muted;
}

bool sound_play_cue(Sound *s, const char *cue_path, float volume) {
  if (!s || !s->active || !s->audio || !s->resources || s->muted || !cue_path)
    return false;
  float bus_gain = 1.0f;
  if (mt_audio_mixer_gain(&s->mixer, MT_AUDIO_BUS_SFX, &bus_gain) != MT_SUCCESS)
    bus_gain = 1.0f;
  float final_vol = volume * bus_gain;
  if (final_vol <= 0.001f)
    return false;
  if (final_vol > 1.0f)
    final_vol = 1.0f;
  MtAsset asset = {0};
  if (mt_asset_acquire(s->resources, cue_path, MT_ASSET_BYTES, &asset) !=
      MT_SUCCESS)
    return false;
  MtVoice voice = {0};
  const MtResult res =
      mt_audio_play(s->audio, asset, (MtPlayback){final_vol, false}, &voice);
  (void)mt_asset_release(s->resources, asset);
  return res == MT_SUCCESS;
}

void sound_on_transition(Sound *s, State before, State after) {
  if (!s || !s->active || before == after)
    return;
  if (after == FLIGHT)
    (void)sound_play_cue(s, "audio/launch.wav", 0.55f);
  else if (after == COMPLETE)
    (void)sound_play_cue(s, "audio/fanfare.wav", 0.72f);
  else if (after == HIT)
    (void)sound_play_cue(s, "audio/hit.wav", 0.65f);
  else if (after == BLOCKED)
    (void)sound_play_cue(s, "audio/block.wav", 0.65f);
  else if (after == MISS)
    (void)sound_play_cue(s, "audio/miss.wav", 0.50f);
}

void sound_on_star(Sound *s) {
  if (s && s->active)
    (void)sound_play_cue(s, "audio/star.wav", 0.62f);
}

void sound_on_bounce(Sound *s) {
  if (s && s->active)
    (void)sound_play_cue(s, "audio/bounce.wav", 0.62f);
}

void sound_on_well(Sound *s) {
  if (s && s->active)
    (void)sound_play_cue(s, "audio/well.wav", 0.45f);
}

void sound_on_fanfare(Sound *s) {
  if (s && s->active)
    (void)sound_play_cue(s, "audio/fanfare.wav", 0.72f);
}

void sound_close(Sound *s) {
  if (!s)
    return;
  mt_audio_destroy(s->audio);
  mt_resources_destroy(s->resources);
  mt_vfs_close(s->vfs);
  *s = (Sound){0};
}
