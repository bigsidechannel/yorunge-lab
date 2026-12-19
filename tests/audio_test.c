#include "controls/controls.h"
#include <mathot/mathot.h>
#include <math.h>
#include <stdio.h>

/** @file audio_test.c
 * @brief Aynı atışı sessiz ve yalnız belleğe karıştırılan test tonuyla sınar.
 */
#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      fprintf(stderr, "Satır %d: %s\n", __LINE__, #condition);                 \
      return false;                                                            \
    }                                                                          \
  } while (0)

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

static bool exercise(Controls *controls, MtResources *resources,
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
    // İlk 100 ms sessizdir. Tonu yalnız test başlatır ve bitmeden durdurur.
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

int main(int argc, char **argv) {
  MtVfs *files = NULL;
  MtResources *resources = NULL;
  MtAudio *audio = NULL;
  Controls controls = {0};
  bool ok =
      argc == 2 && mt_vfs_open(argv[1], &files) == MT_SUCCESS &&
      mt_resources_create(files, &resources) == MT_SUCCESS &&
      mt_audio_create(resources, MT_AUDIO_OFFLINE, &audio) == MT_SUCCESS &&
      exercise(&controls, resources, audio);
  mt_input_destroy(controls.input);
  mt_audio_destroy(audio);
  mt_resources_destroy(resources);
  mt_vfs_close(files);
  return ok ? 0 : 1;
}
