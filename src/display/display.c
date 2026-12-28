#include "display.h"
#include <math.h>
#include <stdlib.h>

static MtVec2 game_to_world(double gx, double gy) {
  return (MtVec2){-518.0f + 40.0f * (float)gx, -124.0f + 40.0f * (float)gy};
}

static MtResult create_glow_texture(MtRenderer *renderer, MtTexture *out) {
  enum { S = 16 };
  uint8_t rgba[S * S * 4];
  for (int y = 0; y < S; ++y) {
    for (int x = 0; x < S; ++x) {
      float dx = ((float)x + 0.5f - (float)S * 0.5f) / ((float)S * 0.5f);
      float dy = ((float)y + 0.5f - (float)S * 0.5f) / ((float)S * 0.5f);
      float d = sqrtf(dx * dx + dy * dy);
      float a = d >= 1.0f ? 0.0f : (1.0f - d) * (1.0f - d);
      size_t idx = (size_t)(y * S + x) * 4u;
      rgba[idx + 0] = 255;
      rgba[idx + 1] = 255;
      rgba[idx + 2] = 255;
      rgba[idx + 3] = (uint8_t)lroundf(a * 255.0f);
    }
  }
  return mt_texture_create(renderer, (MtImage){S, S, rgba}, out);
}

MtResult display_open(Display *d) {
  *d = (Display){0};
  MtResult result = mt_window_create(
      (MtWindowConfig){"Yörünge Lab", WIDTH, HEIGHT}, &d->window);
  if (result != MT_SUCCESS)
    return result;
  result = mt_renderer_create(d->window, &d->renderer);
  if (result != MT_SUCCESS)
    return result;
  result = create_glow_texture(d->renderer, &d->glow_texture);
  if (result != MT_SUCCESS)
    return result;
  result = mt_particles2_create(
      (MtParticleConfig){DISPLAY_MAX_THRUST, UINT64_C(0x54485255535432)},
      &d->thrust_particles);
  if (result != MT_SUCCESS)
    return result;
  result = mt_particles2_create(
      (MtParticleConfig){DISPLAY_MAX_BURST, UINT64_C(0x594f52554e4745)},
      &d->particles);
  if (result != MT_SUCCESS)
    return result;
  result = mt_camera_rig2_init((MtCamera2){.zoom = 1.0f}, &d->cam_rig);
  if (result != MT_SUCCESS)
    return result;
  d->cam_rig.decay_rate = 2.6f;
  d->cam_rig.max_offset = 18.0f;
  d->cam_rig.max_angle = 0.015f;
  d->zoom_factor = 1.0f;
  d->zoom_active = false;
  d->particle_tint = (MtColor){1.0f, 0.72f, 0.44f, 1.0f};
  d->width = WIDTH;
  d->height = HEIGHT;
  d->pixels = malloc((size_t)WIDTH * HEIGHT * 4);
  return d->pixels ? MT_SUCCESS : MT_ERROR_OUT_OF_MEMORY;
}

void display_close(Display *d) {
  if (d->thrust_particles)
    mt_particles2_destroy(d->thrust_particles);
  if (d->particles)
    mt_particles2_destroy(d->particles);
  if (d->glow_texture.id)
    mt_texture_release(d->renderer, d->glow_texture);
  if (d->texture.id)
    mt_texture_release(d->renderer, d->texture);
  mt_renderer_destroy(d->renderer);
  mt_window_destroy(d->window);
  free(d->pixels);
  *d = (Display){0};
}

MtResult display_update(Display *d, const Game *game) {
  if (!view_paint(d->pixels, WIDTH * 4, game))
    return MT_ERROR_INTERNAL;
  const uint32_t *argb = (const uint32_t *)d->pixels;
  for (size_t i = 0; i < (size_t)WIDTH * HEIGHT; ++i) {
    uint32_t value = argb[i];
    d->pixels[4 * i] = (uint8_t)(value >> 16);
    d->pixels[4 * i + 1] = (uint8_t)(value >> 8);
    d->pixels[4 * i + 2] = (uint8_t)value;
    d->pixels[4 * i + 3] = (uint8_t)(value >> 24);
  }
  MtTexture next;
  MtResult result = mt_texture_create(
      d->renderer, (MtImage){WIDTH, HEIGHT, d->pixels}, &next);
  if (result != MT_SUCCESS)
    return result;
  if (d->texture.id)
    mt_texture_release(d->renderer, d->texture);
  d->texture = next;
  return MT_SUCCESS;
}

bool display_window_to_canvas(const Display *d, SDL_WindowID win_id, float wx,
                              float wy, double *out_px, double *out_py) {
  if (!d || !out_px || !out_py)
    return false;
  int win_w = (int)d->width, win_h = (int)d->height;
  SDL_Window *sdl_win = win_id ? SDL_GetWindowFromID(win_id) : NULL;
  if (sdl_win)
    (void)SDL_GetWindowSize(sdl_win, &win_w, &win_h);
  if (win_w <= 0 || win_h <= 0)
    return false;
  const float scale =
      fminf((float)win_w / (float)WIDTH, (float)win_h / (float)HEIGHT);
  if (scale <= 0.0f)
    return false;
  const float ox = ((float)win_w - (float)WIDTH * scale) * 0.5f;
  const float oy = ((float)win_h - (float)HEIGHT * scale) * 0.5f;
  *out_px = (double)((wx - ox) / scale);
  *out_py = (double)((wy - oy) / scale);
  return true;
}

bool display_fx_step(Display *d, const Game *game, State prev_state,
                     int prev_stars, int prev_bounces, bool prev_in_well,
                     uint64_t dt_ns) {
  if (!d || !d->particles || !d->thrust_particles || !game)
    return false;
  if (game->menu) {
    mt_particles2_clear(d->thrust_particles);
    mt_particles2_clear(d->particles);
    d->cam_rig.trauma = 0.0f;
    d->zoom_factor = 1.0f;
    d->zoom_active = false;
    return false;
  }
  const Mission *m = active_mission(game);
  const MtVec2 cap = game_to_world(game->x, capsule_altitude(game, game->x));

  if (prev_state != FLIGHT && game->state == FLIGHT) {
    (void)mt_camera_rig2_shake(&d->cam_rig, 0.18f);
    d->particle_tint = (MtColor){1.0f, 0.72f, 0.44f, 1.0f};
    const MtEmitter2 burst = {
        .origin = game_to_world(0.0, 0.0),
        .velocity_min = {-70.0f, -20.0f},
        .velocity_max = {50.0f, 95.0f},
        .acceleration = {0.0f, -140.0f},
        .lifetime_min_ns = UINT64_C(180000000),
        .lifetime_max_ns = UINT64_C(380000000),
        .size = 11.0f,
    };
    (void)mt_particles2_burst(d->particles, burst, 18, NULL);
  }
  if (game->bounces > prev_bounces && game->bounce_x > 0.0) {
    (void)mt_camera_rig2_shake(&d->cam_rig, 0.24f);
    d->particle_tint = (MtColor){0.25f, 0.92f, 1.0f, 1.0f};
    const MtEmitter2 bounce_burst = {
        .origin = game_to_world(game->bounce_x, 0.0),
        .velocity_min = {-120.0f, 60.0f},
        .velocity_max = {120.0f, 220.0f},
        .acceleration = {0.0f, -260.0f},
        .lifetime_min_ns = UINT64_C(220000000),
        .lifetime_max_ns = UINT64_C(480000000),
        .size = 13.0f,
    };
    (void)mt_particles2_burst(d->particles, bounce_burst, 26, NULL);
  }
  if (!prev_in_well && game->in_well && m->well_mu != 0.0) {
    d->particle_tint = m->well_mu > 0.0 ? (MtColor){0.72f, 0.45f, 1.0f, 1.0f}
                                        : (MtColor){1.0f, 0.42f, 0.85f, 1.0f};
    const MtEmitter2 well_shimmer = {
        .origin = cap,
        .velocity_min = {-80.0f, -80.0f},
        .velocity_max = {80.0f, 80.0f},
        .acceleration = {0.0f, 0.0f},
        .lifetime_min_ns = UINT64_C(240000000),
        .lifetime_max_ns = UINT64_C(480000000),
        .size = 11.0f,
    };
    (void)mt_particles2_burst(d->particles, well_shimmer, 20, NULL);
  }
  if (game->stars_collected > prev_stars) {
    d->particle_tint = (MtColor){1.0f, 0.88f, 0.30f, 1.0f};
    MtVec2 origin = cap;
    for (int i = 0; i < m->star_count && i < MAX_STARS; ++i) {
      if (game->stars_got[i] && m->star_x[i] > 0.0)
        origin = game_to_world(m->star_x[i], m->star_y[i]);
    }
    const MtEmitter2 star_burst = {
        .origin = origin,
        .velocity_min = {-125.0f, -125.0f},
        .velocity_max = {125.0f, 125.0f},
        .acceleration = {0.0f, -60.0f},
        .lifetime_min_ns = UINT64_C(280000000),
        .lifetime_max_ns = UINT64_C(560000000),
        .size = 14.0f,
    };
    (void)mt_particles2_burst(d->particles, star_burst, 28, NULL);
  }
  if (prev_state == FLIGHT && game->state != FLIGHT) {
    if (game->state == HIT || game->state == COMPLETE) {
      (void)mt_camera_rig2_shake(&d->cam_rig, 0.24f);
      if (mt_tween_init((MtTweenSpec){.from = 1.032f,
                                      .to = 1.0f,
                                      .duration = 0.42f,
                                      .ease = MT_EASE_OUT_BACK},
                        &d->zoom_tween) == MT_SUCCESS)
        d->zoom_active = true;
      d->particle_tint = (MtColor){0.38f, 0.94f, 0.78f, 1.0f};
      const MtEmitter2 win_burst = {
          .origin = cap,
          .velocity_min = {-140.0f, 50.0f},
          .velocity_max = {140.0f, 210.0f},
          .acceleration = {0.0f, -260.0f},
          .lifetime_min_ns = UINT64_C(350000000),
          .lifetime_max_ns = UINT64_C(780000000),
          .size = 14.0f,
      };
      (void)mt_particles2_burst(d->particles, win_burst, 44, NULL);
    } else if (game->state == BLOCKED) {
      (void)mt_camera_rig2_shake(&d->cam_rig, 0.50f);
      if (mt_tween_init((MtTweenSpec){.from = 0.985f,
                                      .to = 1.0f,
                                      .duration = 0.24f,
                                      .ease = MT_EASE_OUT_QUAD},
                        &d->zoom_tween) == MT_SUCCESS)
        d->zoom_active = true;
      d->particle_tint = (MtColor){1.0f, 0.60f, 0.28f, 1.0f};
      const MtEmitter2 hit_burst = {
          .origin = cap,
          .velocity_min = {-180.0f, -90.0f},
          .velocity_max = {45.0f, 150.0f},
          .acceleration = {0.0f, -320.0f},
          .lifetime_min_ns = UINT64_C(220000000),
          .lifetime_max_ns = UINT64_C(520000000),
          .size = 12.0f,
      };
      (void)mt_particles2_burst(d->particles, hit_burst, 34, NULL);
    } else if (game->state == MISS) {
      (void)mt_camera_rig2_shake(&d->cam_rig, 0.14f);
      d->particle_tint = (MtColor){0.52f, 0.66f, 1.0f, 1.0f};
      const MtEmitter2 dust = {
          .origin = cap,
          .velocity_min = {-75.0f, 25.0f},
          .velocity_max = {75.0f, 95.0f},
          .acceleration = {0.0f, -220.0f},
          .lifetime_min_ns = UINT64_C(200000000),
          .lifetime_max_ns = UINT64_C(420000000),
          .size = 10.0f,
      };
      (void)mt_particles2_burst(d->particles, dust, 16, NULL);
    }
  }
  const MtEmitter2 trail = {
      .origin = cap,
      .velocity_min = {-45.0f, -35.0f},
      .velocity_max = {15.0f, 35.0f},
      .acceleration = {0.0f, -45.0f},
      .lifetime_min_ns = UINT64_C(140000000),
      .lifetime_max_ns = UINT64_C(300000000),
      .size = 9.0f,
      .emit_interval_ns = UINT64_C(16000000),
  };
  (void)mt_particles2_step(d->thrust_particles,
                           game->state == FLIGHT ? &trail : NULL, dt_ns);
  (void)mt_particles2_step(d->particles, NULL, dt_ns);
  MtCamera2 unused = {0};
  const float dt = (float)((double)dt_ns * 1e-9);
  if (d->zoom_active) {
    float z = 1.0f;
    if (mt_tween_step(&d->zoom_tween, dt, &z) == MT_SUCCESS)
      d->zoom_factor = z;
    if (d->zoom_tween.finished) {
      d->zoom_factor = 1.0f;
      d->zoom_active = false;
    }
  }
  (void)mt_camera_rig2_step(&d->cam_rig,
                            (MtCameraFollowSpec){{0.0f, 0.0f}, 12.0f, dt},
                            &unused);
  return mt_particles2_stats(d->thrust_particles).alive > 0 ||
         mt_particles2_stats(d->particles).alive > 0 ||
         d->cam_rig.trauma > 0.001f || d->zoom_active;
}

static void append_pool_sprites(const MtParticlePool2 *pool, MtTexture tex,
                                MtColor tint, MtSprite *batch,
                                size_t *sprite_count, size_t max_total) {
  size_t pcount = 0;
  const MtParticle2 *items = pool ? mt_particles2_items(pool, &pcount) : NULL;
  if (!items || !pcount || !tex.id)
    return;
  for (size_t i = 0; i < pcount && *sprite_count < max_total; ++i) {
    const float life =
        items[i].lifetime_ns > 0
            ? 1.0f - (float)((double)items[i].age_ns /
                             (double)items[i].lifetime_ns)
            : 0.0f;
    if (life <= 0.0f)
      continue;
    const float sz = items[i].size * (0.45f + 0.55f * life);
    batch[(*sprite_count)++] = (MtSprite){
        .texture = tex,
        .center = items[i].position,
        .size = {sz, sz},
        .tint = {tint.r, tint.g, tint.b, life * 0.9f},
    };
  }
}

MtResult display_present(Display *d, bool *retry, MtImage *capture) {
  float scale =
      fminf((float)d->width / (float)WIDTH, (float)d->height / (float)HEIGHT);
  MtCamera2 cam = {.zoom = scale};
  const float eff_scale = scale * (d->zoom_active ? d->zoom_factor : 1.0f);
  cam.zoom = eff_scale;
  if (d->cam_rig.trauma > 0.001f) {
    d->cam_rig.base = (MtCamera2){.zoom = eff_scale};
    (void)mt_camera_rig2_step(&d->cam_rig,
                              (MtCameraFollowSpec){{0.0f, 0.0f}, 0.0f, 0.0f},
                              &cam);
  }
  MtSprite batch[1 + DISPLAY_MAX_PARTICLES];
  batch[0] = (MtSprite){
      .texture = d->texture, .size = {WIDTH, HEIGHT}, .tint = {1, 1, 1, 1}};
  size_t sprite_count = 1;
  append_pool_sprites(d->thrust_particles, d->glow_texture,
                      (MtColor){1.0f, 0.72f, 0.42f, 1.0f}, batch, &sprite_count,
                      1 + DISPLAY_MAX_PARTICLES);
  append_pool_sprites(d->particles, d->glow_texture, d->particle_tint, batch,
                      &sprite_count, 1 + DISPLAY_MAX_PARTICLES);
  MtRenderer *r = d->renderer;
  MtResult result = mt_renderer_sprites(r, cam, batch, sprite_count);
  if (result != MT_SUCCESS)
    return result;
  uint64_t before = mt_renderer_stats(r).frames;
  const MtColor bg = {0.002732f, 0.004777f, 0.012983f, 1};
  result = capture ? mt_renderer_capture(r, bg, capture)
                   : mt_renderer_present(r, bg);
  if (result != MT_SUCCESS)
    return result;
  MtFrameStats stats = mt_renderer_stats(r);
  *retry = stats.frames == before || stats.width != d->width ||
           stats.height != d->height;
  if (stats.width && stats.height) {
    d->width = stats.width;
    d->height = stats.height;
  }
  return MT_SUCCESS;
}

bool display_event(Display *d, const SDL_Event *event) {
  if (event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED &&
      event->window.data1 > 0 && event->window.data2 > 0) {
    d->width = (unsigned)event->window.data1;
    d->height = (unsigned)event->window.data2;
    return true;
  }
  return event->type == SDL_EVENT_WINDOW_EXPOSED ||
         event->type == SDL_EVENT_WINDOW_RESTORED;
}
