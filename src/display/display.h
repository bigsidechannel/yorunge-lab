#ifndef YORUNGE_DISPLAY_H
#define YORUNGE_DISPLAY_H
#include "view.h"
#include <mathot/mathot.h>

/** @file display.h
 * @brief Oyun sahnesini, çift havuzlu GPU parçacıklarını ve kamera sarsıntısını
 * mathot üzerinden Vulkan penceresine sunar.
 */

enum {
  DISPLAY_MAX_THRUST = 96,
  DISPLAY_MAX_BURST = 160,
  DISPLAY_MAX_PARTICLES = DISPLAY_MAX_THRUST + DISPLAY_MAX_BURST
};

typedef struct {
  MtWindow *window;
  MtRenderer *renderer;
  MtTexture texture;
  MtTexture glow_texture;
  MtParticlePool2 *thrust_particles;
  MtParticlePool2 *particles;
  MtCameraRig2 cam_rig;
  MtTween zoom_tween;
  float zoom_factor;
  bool zoom_active;
  MtColor particle_tint;
  uint8_t *pixels;
  unsigned width, height;
} Display;

MtResult display_open(Display *d);
void display_close(Display *d);
MtResult display_update(Display *d, const Game *game);
bool display_fx_step(Display *d, const Game *game, State prev_state,
                     int prev_stars, int prev_bounces, bool prev_in_well,
                     uint64_t dt_ns);
bool display_window_to_canvas(const Display *d, SDL_WindowID win_id, float wx,
                              float wy, double *out_px, double *out_py);
bool display_event(Display *d, const SDL_Event *event);
MtResult display_present(Display *d, bool *retry, MtImage *capture);
#endif
