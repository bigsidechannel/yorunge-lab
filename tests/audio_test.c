#include "controls/controls.h"
#include "sound/sound.h"
#include <math.h>
#include <mathot/mathot.h>
#include <stdio.h>

/** @file audio_test.c
 * @brief Hem motor tonu hem Yörünge Lab ses efektlerini aygıtsız sınar.
 */
#define CHECK(condition)                                                         do {                                                                             if (!(condition)) {                                                              fprintf(stderr, "Satır %d: %s\n", __LINE__, #condition);                      return false;                                                                }                                                                            } while (0)

/** @brief Bir fizik adımı süresince iki kanalın da beklenen durumda olduğunu
 * doğrular. */
static bool mix_step(MtAudio *audio, bool audible) {
  enum { FRAMES = 480 };
  float pcm[FRAMES * 2];
  CHECK(mt_audio_mix(audio, pcm, FRAMES) == MT_SUCCESS);
  float peak[2] = {0};
  for (size_t i = 0; i < FRAMES * 2; ++i) {
    CHECK(isfinite(pcm[i]));
    peak[i % 2] = fmaxf(peak[i % 2], fabsf(pcm[i]));
  }
  for (int i = 0; i < 2; ++i)
    CHECK(audible ? peak[i] > 0.01f : peak[i] == 0);
  return true;
}

static bool exercise_fixture(Controls *controls, MtResources *resources,
                             MtAudio *audio) {
  Game game = game_start();
  CHECK(controls_init(controls, 0) == MT_SUCCESS);
  CHECK(mix_step(audio, false));
  CHECK(controls_key(controls, SDLK_SPACE, false, 0) == MT_SUCCESS);
  MtVoice voice = {0};
  for (unsigned i = 1; i <= 300; ++i) {
    controls_frame(controls, &game, i * UINT64_C(10000000), false);
    if (i == 1)
      CHECK(game.state == FLIGHT);
    if (i == 11) {
      MtAsset asset = {0};
      CHECK(mt_asset_acquire(resources, "audio/tone.wav", MT_ASSET_BYTES,
                             &asset) == MT_SUCCESS);
      CHECK(mt_audio_play(audio, asset, (MtPlayback){1, false}, &voice) ==
            MT_SUCCESS);
      CHECK(mt_asset_release(resources, asset) == MT_SUCCESS);
    }
    if (i == 21) {
      CHECK(mt_audio_playing(audio, voice));
      CHECK(mt_audio_stop(audio, voice) == MT_SUCCESS);
      CHECK(!mt_audio_playing(audio, voice));
      CHECK(mt_resources_stats(resources).released == 1);
    }
    CHECK(mix_step(audio, i >= 11 && i <= 20));
  }
  CHECK(game.state == MISS && game.count == 1);
  return true;
}

static bool exercise_game_sound(const char *asset_root) {
  Sound s = {0};
  CHECK(sound_init(&s, asset_root, MT_AUDIO_OFFLINE) && s.active);
  CHECK(mix_step(s.audio, false));

  // Fırlatma, isabet, engel ve ıskalama geçişlerinin her biri ses üretir.
  const State pairs[][2] = {
      {AIM, FLIGHT}, {FLIGHT, HIT}, {FLIGHT, BLOCKED}, {FLIGHT, MISS}};
  for (size_t k = 0; k < sizeof(pairs) / sizeof(*pairs); ++k) {
    sound_on_transition(&s, pairs[k][0], pairs[k][1]);
    CHECK(mix_step(s.audio, true));
    for (int i = 0; i < 40; ++i) {
      float drain[480 * 2];
      CHECK(mt_audio_mix(s.audio, drain, 480) == MT_SUCCESS);
    }
    sound_collect(&s);
    CHECK(mix_step(s.audio, false));
  }

  // Zıplama platformu sekme sesi üretir.
  sound_on_bounce(&s);
  CHECK(mix_step(s.audio, true));
  for (int i = 0; i < 40; ++i) {
    float drain[480 * 2];
    CHECK(mt_audio_mix(s.audio, drain, 480) == MT_SUCCESS);
  }
  sound_collect(&s);
  CHECK(mix_step(s.audio, false));

  // Çekim kuyusu ve zafer fanfarı sesleri de üretilir.
  sound_on_well(&s);
  CHECK(mix_step(s.audio, true));
  for (int i = 0; i < 40; ++i) {
    float drain[480 * 2];
    CHECK(mt_audio_mix(s.audio, drain, 480) == MT_SUCCESS);
  }
  sound_collect(&s);
  CHECK(mix_step(s.audio, false));
  sound_on_fanfare(&s);
  CHECK(mix_step(s.audio, true));
  for (int i = 0; i < 50; ++i) {
    float drain[480 * 2];
    CHECK(mt_audio_mix(s.audio, drain, 480) == MT_SUCCESS);
  }
  sound_collect(&s);
  CHECK(mix_step(s.audio, false));

  // Bonus yıldız parıltısı da ses üretir.
  sound_on_star(&s);
  CHECK(mix_step(s.audio, true));
  for (int i = 0; i < 40; ++i) {
    float drain[480 * 2];
    CHECK(mt_audio_mix(s.audio, drain, 480) == MT_SUCCESS);
  }
  sound_collect(&s);
  CHECK(mix_step(s.audio, false));

  // Sessiz kipte yeni geçiş ses üretmez.
  CHECK(sound_toggle_mute(&s));
  sound_on_transition(&s, AIM, FLIGHT);
  CHECK(mix_step(s.audio, false));
  CHECK(!sound_toggle_mute(&s));

  sound_close(&s);
  return true;
}

int main(int argc, char **argv) {
  MtVfs *files = NULL;
  MtResources *resources = NULL;
  MtAudio *audio = NULL;
  Controls controls = {0};
  bool ok =
      argc == 3 && mt_vfs_open(argv[1], &files) == MT_SUCCESS &&
      mt_resources_create(files, &resources) == MT_SUCCESS &&
      mt_audio_create(resources, MT_AUDIO_OFFLINE, &audio) == MT_SUCCESS &&
      exercise_fixture(&controls, resources, audio) &&
      exercise_game_sound(argv[2]);
  controls_shutdown(&controls);
  mt_audio_destroy(audio);
  mt_resources_destroy(resources);
  mt_vfs_close(files);
  return ok ? 0 : 1;
}
