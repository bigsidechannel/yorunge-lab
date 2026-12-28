#include "game.h"
#include <math.h>
#include <stdint.h>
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
          fabs(g.x - current_target(&g)) <= missions[i].radius);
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

  /* v1.1.0: Yercekimi, ruzgar, son atis tekrari ve CSV disa aktarma */
  g = game_start();
  double r_earth = range(&g);
  cycle_gravity(&g); /* Mars */
  CHECK(fabs(gravity_value(&g) - 3.71) < 1e-6 && range(&g) > r_earth * 2.0);
  cycle_gravity(&g); /* Ay */
  CHECK(fabs(gravity_value(&g) - 1.62) < 1e-6);
  cycle_gravity(&g); /* Dunya */
  cycle_wind(&g);    /* +1 m/s */
  CHECK(g.wind_level == 1 && range(&g) > r_earth);
  launch(&g);
  advance(&g, 10);
  CHECK(g.count == 1);
  adjust(&g, 10, 1);
  CHECK(replay_last_shot(&g) && g.state == FLIGHT && g.angle == 35 &&
        g.speed == 10);
  advance(&g, 10);
  const char *csv_path = "yorunge_test_export.csv";
  CHECK(game_export_csv(&g, csv_path));
  FILE *cf = fopen(csv_path, "rb");
  CHECK(cf != NULL);
  char hdr[128] = {0};
  CHECK(fgets(hdr, sizeof hdr, cf) != NULL);
  fclose(cf);
  remove(csv_path);

  /* v1.4.0: 6 gorev, yorunge kapisi, yildiz toplama, 3 yildiz/puan ve YL1/YL2 profil */
  g = game_start();
  select_mission(&g, 3); /* Ikiz kanyon: duvar + yorunge kapisi */
  CHECK(g.level == 3 && missions[3].gate_x > 0.0);
  adjust(&g, 55 - g.angle, 12 - g.speed); /* 55 deg, 12 m/s: kapi penceresi + yildiz + isabet */
  launch(&g);
  advance(&g, 10);
  CHECK(g.state == HIT && g.star_collected && g.best_stars[3] == 3 &&
        g.last_shot_score >= 300 && g.total_score >= 300);
  /* Kapi sutununa carpan atis BLOCKED olmali (dusuk aci) */
  select_mission(&g, 5); /* Mars yorungesi: varsayilan Mars g=3.71 + kapi */
  CHECK(g.gravity_mode == 1 && fabs(gravity_value(&g) - 3.71) < 1e-6);
  adjust(&g, 20 - g.angle, 8 - g.speed);
  launch(&g);
  advance(&g, 10);
  CHECK(g.state == BLOCKED && fabs(g.x - missions[5].gate_x) < 1e-9);
  /* Mars yorungesi kazanan atis: 34 deg, 8 m/s */
  adjust(&g, 34 - g.angle, 8 - g.speed);
  launch(&g);
  advance(&g, 10);
  CHECK(g.state == HIT && g.star_collected && g.best_stars[5] == 3);
  /* Kilavuz ac/kapa ve YL2 profil kaydi */
  toggle_guide(&g);
  CHECK(g.show_guide);
  CHECK(game_save_profile(&g, profile_path));
  Game loaded2 = game_start();
  CHECK(game_load_profile(&loaded2, profile_path));
  CHECK(loaded2.show_guide && loaded2.best_stars[3] == 3 &&
        loaded2.best_stars[5] == 3 && loaded2.total_score == g.total_score);
  /* Eski YL1 profil geriye uyumlulugu */
  FILE *yl1 = fopen(profile_path, "wb");
  CHECK(yl1 != NULL);
  const char *yl1_body = "YL1 1 1 10 1 0.1000 0 -1.0000 0 -1.0000";
  uint32_t h = 2166136261u;
  for (size_t i = 0; yl1_body[i]; ++i) {
    h ^= (uint8_t)yl1_body[i];
    h *= 16777619u;
  }
  fprintf(yl1, "%s %08x\n", yl1_body, h);
  fclose(yl1);
  Game loaded_old = game_start();
  CHECK(game_load_profile(&loaded_old, profile_path));
  CHECK(loaded_old.english && loaded_old.color_mode == 1 &&
        loaded_old.filter_speed == 10 && loaded_old.cleared[0]);
  remove(profile_path);

  /* v1.5.0: Sekme platformu (Mission 7), hareketli hedef (Mission 8), sonsuz mod, fare nisani ve YL3 */
  g = game_start();
  select_mission(&g, 6); /* Sekme vadisi */
  adjust(&g, 64 - g.angle, 9 - g.speed);
  launch(&g);
  advance(&g, 10);
  CHECK(g.state == HIT && g.bounces == 1 && g.bounce_x > 5.5 &&
        g.bounce_x < 7.3 && g.last_shot_score >= 250);
  /* Hareketli hedef salinimi */
  select_mission(&g, 7);
  double t0 = current_target(&g);
  CHECK(tick_world(&g, 1.0));
  double t1 = current_target(&g);
  CHECK(fabs(t1 - t0) > 0.5);
  /* Fare nisani ve menu tiklamalari */
  g = game_start();
  CHECK(aim_from_screen(&g, 320.0, 260.0) && g.angle >= 20 && g.angle <= 70 &&
        g.speed >= 8 && g.speed <= 13);
  CHECK(launch_button_hit(960.0, 480.0) && !launch_button_hit(100.0, 100.0));
  CHECK(menu_hit_mission(150.0, 240.0) == 0 &&
        menu_hit_mission(900.0, 135.0) == LEVELS);
  /* Sonsuz mod: 10 ardisik rastgele gorev hepsi cozulebilir ve seri artar */
  CHECK(start_endless(&g, UINT64_C(424242)));
  for (int k = 0; k < 10; ++k) {
    CHECK(g.endless_mode);
    bool solved = false;
    for (int spd = 8; spd <= 13 && !solved; ++spd) {
      for (int ang = 20; ang <= 70 && !solved; ++ang) {
        Game probe = g;
        probe.angle = ang;
        probe.speed = spd;
        launch(&probe);
        advance(&probe, 10.0);
        if (probe.state == HIT) {
          adjust(&g, ang - g.angle, spd - g.speed);
          launch(&g);
          advance(&g, 10.0);
          solved = (g.state == HIT);
        }
      }
    }
    CHECK(solved && g.endless_streak == k + 1 && g.best_streak == k + 1);
    launch(&g); /* Yeni rastgele goreve gec */
  }
  CHECK(game_save_profile(&g, profile_path));
  Game loaded3 = game_start();
  CHECK(game_load_profile(&loaded3, profile_path) && loaded3.best_streak == 10);
  remove(profile_path);

  /* v1.2.0: Parabol analitigi (tepe noktasi ve ucus suresi) */
  g = game_start();
  adjust(&g, 10, 0); /* 45 derece, 10 m/s, Dunya g=10, ruzgar=0 */
  ParabolaAnalytics pa = game_parabola_analytics(&g);
  CHECK(fabs(pa.x_peak - 5.0) < 1e-6 && fabs(pa.y_peak - 2.5) < 1e-6 &&
        fabs(pa.range_x - 10.0) < 1e-6 &&
        fabs(pa.t_flight - 2.0 * pa.t_peak) < 1e-9);
  CHECK(fabs(altitude(&g, pa.x_peak) - pa.y_peak) < 1e-6);
  cycle_gravity(&g); /* Mars g=3.71 -> tepe yuksekligi artmali */
  ParabolaAnalytics pa_mars = game_parabola_analytics(&g);
  CHECK(pa_mars.y_peak > pa.y_peak * 2.5 && pa_mars.t_flight > pa.t_flight * 2.5);
}
