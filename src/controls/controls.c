#include "controls.h"

enum { LEFT, RIGHT, UP, DOWN, FIRE };
enum {
  STEP_NS = 10000000,
  MAX_FRAME_NS = 50000000,
  CAPACITY = MT_INPUT_EVENTS / 2
};
static const struct {
  SDL_Keycode key;
  unsigned action;
} bindings[] = {{SDLK_LEFT, LEFT}, {SDLK_RIGHT, RIGHT}, {SDLK_UP, UP},
                {SDLK_DOWN, DOWN}, {SDLK_SPACE, FIRE},  {SDLK_RETURN, FIRE}};
enum { BINDINGS = sizeof(bindings) / sizeof(*bindings) };

MtResult controls_init(Controls *c, uint64_t start_ns) {
  *c = (Controls){.last_ns = start_ns};
  MtResult result = mt_input_create(STEP_NS, &c->input);
  for (unsigned i = 0; result == MT_SUCCESS && i < BINDINGS; ++i)
    result = mt_input_bind(c->input, bindings[i].key, bindings[i].action);
  return result;
}

static uint64_t game_time(const Controls *c, uint64_t now) {
  if (c->paused || now <= c->last_ns)
    return c->elapsed_ns;
  uint64_t delta = now - c->last_ns;
  return c->elapsed_ns + (delta > MAX_FRAME_NS ? MAX_FRAME_NS : delta);
}

MtResult controls_key(Controls *c, SDL_Keycode key, bool repeat,
                      uint64_t time_ns) {
  unsigned i = 0;
  while (i < BINDINGS && bindings[i].key != key)
    ++i;
  if (i == BINDINGS || (bindings[i].action == FIRE && repeat) || c->paused)
    return MT_SUCCESS;
  if (c->count == CAPACITY)
    return MT_ERROR_OUT_OF_MEMORY;
  // SDL zaten tekrarları ayırıyor. Her kabul edilen basış tek bir darbedir.
  uint64_t time = game_time(c, time_ns);
  MtResult result = mt_input_push(c->input, (MtKeyEvent){time, key, true});
  if (result != MT_SUCCESS)
    return result;
  result = mt_input_push(c->input, (MtKeyEvent){time, key, false});
  if (result != MT_SUCCESS)
    return result;
  // MtStep sayıları taşır. Aynı adımda önce hangi tuşa basıldığını sakla.
  c->order[(c->head + c->count) % CAPACITY] = bindings[i].action;
  ++c->count;
  return MT_SUCCESS;
}

bool controls_frame(Controls *c, Game *game, uint64_t now_ns, bool minimized) {
  if (!minimized)
    c->elapsed_ns = game_time(c, now_ns);
  c->last_ns = now_ns;
  c->paused = minimized;
  bool dirty = false;
  MtStep step;
  while (mt_input_step(c->input, c->elapsed_ns, &step)) {
    while (c->count) {
      unsigned action = c->order[c->head];
      if (!step.actions[action].presses)
        break;
      --step.actions[action].presses;
      c->head = (c->head + 1) % CAPACITY;
      --c->count;
      dirty = true;
      if (action == FIRE)
        launch(game);
      else
        adjust(game, (action == RIGHT) - (action == LEFT),
               (action == UP) - (action == DOWN));
    }
    if (game->state == FLIGHT) {
      advance(game, (double)STEP_NS * 1e-9);
      dirty = true;
    }
  }
  return dirty;
}
