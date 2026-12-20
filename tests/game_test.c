#include "game.h"
#include <math.h>
#include <stdio.h>
#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      fprintf(stderr, "line %d: %s\n", __LINE__, #expr);                       \
      return 1;                                                                \
    }                                                                          \
  } while (0)
int main(void) {
  Game g = game_start();
  adjust(&g, 10, 0);
  CHECK(fabs(range(&g) - 10) < 1e-9 && fabs(altitude(&g, 5) - 2.5) < 1e-9);
  CHECK(tangent_angle(&g, 0) > 0 && fabs(tangent_angle(&g, 5)) < 1e-9 &&
        tangent_angle(&g, 10) < 0);
  launch(&g);
  advance(&g, .1);
  adjust(&g, 1, 1);
  CHECK(g.state == FLIGHT && g.angle == 45 && g.speed == 10);
  advance(&g, 10);
  CHECK(g.state == MISS && g.count == 1);
  for (int i = 0; i < 15; i++) {
    launch(&g);
    advance(&g, 10);
  }
  CHECK(g.count == HISTORY);
  adjust(&g, -99, 99);
  CHECK(g.angle == 20 && g.speed == 13);
  for (int i = 0; i < LEVELS; i++) {
    CHECK(g.level == i);
    if (i == 1) {
      launch(&g);
      advance(&g, 10);
      CHECK(g.state == BLOCKED && g.x == 6);
    }
    for (int speed = 8; speed <= 13 && g.state != HIT; speed++) {
      for (int a = 20; a <= 70 && g.state != HIT; a++) {
        adjust(&g, a - g.angle, speed - g.speed);
        launch(&g);
        advance(&g, 10);
      }
    }
    CHECK(g.state == HIT &&
          fabs(g.x - missions[i].target) <= missions[i].radius);
    launch(&g);
  }
  CHECK(g.state == COMPLETE);
  launch(&g);
  CHECK(g.state == AIM && !g.level && !g.count);

  /* #1: 10 m/s hizda 35 ve 55 derece esit menzili ve sabit hiz filtresi */
  g = game_start();
  double r35 = range(&g);
  launch(&g);
  advance(&g, 10);
  double err35 = g.trials[0].error;
  adjust(&g, 20, 0); /* 55 derece, 10 m/s */
  double r55 = range(&g);
  CHECK(fabs(r35 - r55) < 1e-9);
  launch(&g);
  advance(&g, 10);
  adjust(&g, 0, 2); /* 12 m/s */
  launch(&g);
  advance(&g, 10);
  CHECK(g.count == 3);
  set_speed_filter(&g, 10);
  TrialStats st10 = trial_stats(&g);
  CHECK(st10.count == 2 && fabs(st10.mean_error - err35) < 1e-9);
  set_speed_filter(&g, 8);
  TrialStats st8 = trial_stats(&g);
  CHECK(st8.count == 0 && st8.hits == 0 && st8.mean_error == 0.0);
  cycle_speed_filter(&g);
  CHECK(g.filter_speed == 9);

  /* #2: Ana menu, dogrudan gorev secimi (temiz kayit) ve yeniden oynama */
  toggle_menu(&g);
  CHECK(g.menu);
  adjust(&g, 1, 0);
  CHECK(g.level == 1);
  launch(&g);
  CHECK(!g.menu && g.level == 1 && g.count == 0 && g.state == AIM);
  launch(&g);
  advance(&g, 10);
  CHECK(g.count == 1);
  reset_mission(&g);
  CHECK(g.level == 1 && g.count == 0 && g.state == AIM);
  select_mission(&g, 2);
  CHECK(g.level == 2 && g.count == 0 && g.state == AIM);

  /* v1.0.0: Dil, erisilebilirlik renk kipi ve profil kayit/yukleme */
  toggle_language(&g);
  toggle_color_mode(&g);
  CHECK(g.english && g.color_mode == 1);
  g.cleared[0] = true;
  g.best_error[0] = 0.125;
  const char *profile_path = "yorunge_test_profile.dat";
  CHECK(game_save_profile(&g, profile_path));
  Game loaded = game_start();
  CHECK(game_load_profile(&loaded, profile_path));
  CHECK(loaded.english && loaded.color_mode == 1 && loaded.cleared[0] &&
        fabs(loaded.best_error[0] - 0.125) < 1e-3);
  /* Bozuk profil dosyasi reddedilmeli ve durum korunmali */
  FILE *bad = fopen(profile_path, "wb");
  CHECK(bad != NULL);
  fputs("YL1 0 0 0 0 -1 0 -1 0 -1 deadbeef\n", bad);
  fclose(bad);
  CHECK(!game_load_profile(&loaded, profile_path));
  CHECK(loaded.english && loaded.color_mode == 1);
  remove(profile_path);
}
