#include "storage/storage.h"
#include <math.h>
#include <mathot/events.h>
#include <mathot/tween.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(cond)                                                            \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "storage_test failed at line %d: %s\n", __LINE__,        \
              #cond);                                                          \
      return 1;                                                                \
    }                                                                          \
  } while (0)

typedef struct {
  uint32_t seen[8];
  size_t count;
} BusRecorder;

static void bus_cb(MtBusEvent ev, void *user) {
  BusRecorder *rec = (BusRecorder *)user;
  if (rec && rec->count < 8)
    rec->seen[rec->count++] = ev.type;
}

int main(void) {
  const char *prof_path = "/tmp/yorunge_test_profile.mtsave";
  const char *work_path = "/tmp/yorunge_test_workshop.mtsave";
  remove(prof_path);
  remove(work_path);

  /* 1. MtSave profil gidiş-dönüş doğrulaması */
  Game g = game_start();
  g.english = true;
  g.color_mode = 1;
  set_speed_filter(&g, 11);
  g.show_guide = true;
  g.total_score = 3450;
  g.best_streak = 9;
  g.daily_date = 20261228u;
  g.daily_cleared = true;
  g.daily_best_score = 520;
  for (int i = 0; i < LEVELS; ++i) {
    g.cleared[i] = (i % 2 == 0);
    g.best_stars[i] = (i % 3) + 1;
    g.best_error[i] = 0.05 * (double)(i + 1);
  }
  CHECK(storage_save_profile(&g, prof_path));

  Game loaded = game_start();
  CHECK(storage_load_profile(&loaded, prof_path));
  CHECK(loaded.english == true && loaded.color_mode == 1 &&
        loaded.filter_speed == 11 && loaded.show_guide == true);
  CHECK(loaded.total_score == 3450 && loaded.best_streak == 9);
  CHECK(loaded.daily_date == 20261228u && loaded.daily_cleared &&
        loaded.daily_best_score == 520);
  for (int i = 0; i < LEVELS; ++i) {
    CHECK(loaded.cleared[i] == g.cleared[i]);
    CHECK(loaded.best_stars[i] == g.best_stars[i]);
    CHECK(fabs(loaded.best_error[i] - g.best_error[i]) < 1e-6);
  }

  /* 2. Bozulmuş sağlama toplamlı MtSave reddi (mevcut durum korunmalı) */
  FILE *corrupt = fopen(prof_path, "a");
  CHECK(corrupt != NULL);
  fprintf(corrupt, "tampered=1\n");
  fclose(corrupt);
  Game guard = loaded;
  CHECK(!storage_load_profile(&guard, prof_path));
  CHECK(guard.total_score == 3450 && guard.best_streak == 9);
  remove(prof_path);

  /* 3. MtSave Görev Atölyesi (Sandbox) kaydı ve yüklemesi */
  Game sb = game_start();
  CHECK(start_sandbox(&sb));
  sandbox_set_tool(&sb, SB_TOOL_TARGET);
  CHECK(sandbox_apply_screen(&sb, 82.0 + 40.0 * 14.2, 484.0 - 40.0 * 1.0));
  sandbox_set_tool(&sb, SB_TOOL_WELL);
  sandbox_toggle_well_sign(&sb); /* İtici (-) */
  CHECK(sandbox_apply_screen(&sb, 82.0 + 40.0 * 9.0, 484.0 - 40.0 * 4.5));
  sandbox_set_tool(&sb, SB_TOOL_PAD);
  CHECK(sandbox_apply_screen(&sb, 82.0 + 40.0 * 6.0, 484.0 - 40.0 * 1.0));
  sandbox_set_tool(&sb, SB_TOOL_STAR);
  CHECK(sandbox_apply_screen(&sb, 82.0 + 40.0 * 7.5, 484.0 - 40.0 * 3.0));
  CHECK(storage_save_sandbox(&sb, work_path));

  Game sb2 = game_start();
  CHECK(start_sandbox(&sb2));
  sandbox_clear_obstacles(&sb2);
  CHECK(sb2.sandbox_mission.well_mu == 0.0 &&
        sb2.sandbox_mission.star_count == 0);
  CHECK(storage_load_sandbox(&sb2, work_path));
  CHECK(fabs(sb2.sandbox_mission.target - 14.2) < 1e-6);
  CHECK(sb2.sandbox_mission.well_mu < 0.0 && sb2.sandbox_well_repel);
  CHECK(fabs(sb2.sandbox_mission.pad_x - 6.0) < 1e-6);
  CHECK(sb2.sandbox_mission.star_count == 3);
  remove(work_path);

  /* 4. MtLight2 + MtOccluder2 2B görüş hattı gölgeleme testi */
  Game lg = game_start();
  select_mission(&lg, 0); /* Görev 1: engelsiz açık görüş */
  double l_clear = storage_compute_target_light(&lg);
  CHECK(l_clear > 0.3);
  select_mission(&lg, 1); /* Görev 2: x=6.0 duvarı görüş hattını keser */
  double l_blocked = storage_compute_target_light(&lg);
  CHECK(l_blocked == 0.0);

  /* 5. MtEventBus FIFO dağıtım testi */
  MtEventBus bus;
  BusRecorder rec = {0};
  mt_event_bus_init(&bus);
  CHECK(mt_event_bus_subscribe(
            &bus, (MtEventSubSpec){.event_type = MT_EVENT_TYPE_ANY,
                                   .handler = bus_cb,
                                   .user_data = &rec}) == MT_SUCCESS);
  CHECK(mt_event_bus_publish(&bus, (MtBusEvent){.type = 1}) == MT_SUCCESS);
  CHECK(mt_event_bus_publish(&bus, (MtBusEvent){.type = 2}) == MT_SUCCESS);
  CHECK(mt_event_bus_publish(&bus, (MtBusEvent){.type = 5}) == MT_SUCCESS);
  size_t dispatched = 0;
  CHECK(mt_event_bus_dispatch(&bus, &dispatched) == MT_SUCCESS);
  CHECK(dispatched == 3 && rec.count == 3 && rec.seen[0] == 1 &&
        rec.seen[1] == 2 && rec.seen[2] == 5);

  /* 6. MtTween kamera zoom eğrisi testi */
  MtTween tw;
  CHECK(mt_tween_init((MtTweenSpec){.from = 1.032f,
                                    .to = 1.0f,
                                    .duration = 0.42f,
                                    .ease = MT_EASE_OUT_BACK},
                      &tw) == MT_SUCCESS);
  float v0 = 0.0f, v1 = 0.0f;
  CHECK(mt_tween_step(&tw, 0.1f, &v0) == MT_SUCCESS && !tw.finished);
  CHECK(mt_tween_step(&tw, 0.4f, &v1) == MT_SUCCESS && tw.finished &&
        fabsf(v1 - 1.0f) < 1e-5f);

  printf("STORAGE_LIGHT_BUS_TWEEN_OK\n");
  return 0;
}
