#include "controls.h"

enum {
  LEFT,
  RIGHT,
  UP,
  DOWN,
  FIRE,
  MENU,
  RESET,
  FILTER,
  M1,
  M2,
  M3,
  M4,
  M5,
  M6,
  M7,
  M8,
  M9,
  M10,
  M11,
  M12,
  LANG,
  COLOR,
  GRAV,
  WIND,
  REPLAY,
  CSV,
  GUIDE,
  ENDLESS,
  DAILY,
  SANDBOX,
  WELL_SIGN,
  SB_CLEAR
};
enum {
  STEP_NS = 10000000,
  MAX_FRAME_NS = 50000000,
  CAPACITY = MT_INPUT_EVENTS / 2
};
static const struct {
  SDL_Keycode key;
  unsigned action;
  bool no_repeat;
} bindings[] = {
    {SDLK_LEFT, LEFT, false},     {SDLK_RIGHT, RIGHT, false},
    {SDLK_UP, UP, false},         {SDLK_DOWN, DOWN, false},
    {SDLK_SPACE, FIRE, true},     {SDLK_RETURN, FIRE, true},
    {SDLK_M, MENU, true},         {SDLK_R, RESET, true},
    {SDLK_F, FILTER, true},       {SDLK_1, M1, true},
    {SDLK_2, M2, true},           {SDLK_3, M3, true},
    {SDLK_4, M4, true},           {SDLK_5, M5, true},
    {SDLK_6, M6, true},           {SDLK_7, M7, true},
    {SDLK_8, M8, true},           {SDLK_9, M9, true},
    {SDLK_0, M10, true},          {SDLK_MINUS, M11, true},
    {SDLK_EQUALS, M12, true},     {SDLK_L, LANG, true},
    {SDLK_C, COLOR, true},        {SDLK_G, GRAV, true},
    {SDLK_W, WIND, true},         {SDLK_P, REPLAY, true},
    {SDLK_E, CSV, true},          {SDLK_T, GUIDE, true},
    {SDLK_N, ENDLESS, true},      {SDLK_D, DAILY, true},
    {SDLK_B, SANDBOX, true},      {SDLK_X, WELL_SIGN, true},
    {SDLK_Z, SB_CLEAR, true},
};
static const struct {
  MtGamepadButton button;
  unsigned action;
} pad_bindings[] = {
    {MT_PAD_DPAD_LEFT, LEFT},       {MT_PAD_DPAD_RIGHT, RIGHT},
    {MT_PAD_DPAD_UP, UP},           {MT_PAD_DPAD_DOWN, DOWN},
    {MT_PAD_SOUTH, FIRE},           {MT_PAD_EAST, MENU},
    {MT_PAD_START, MENU},           {MT_PAD_WEST, FILTER},
    {MT_PAD_NORTH, RESET},          {MT_PAD_LEFT_SHOULDER, GRAV},
    {MT_PAD_RIGHT_SHOULDER, WIND},  {MT_PAD_BACK, GUIDE},
};
enum {
  BINDINGS = sizeof(bindings) / sizeof(*bindings),
  PAD_BINDINGS = sizeof(pad_bindings) / sizeof(*pad_bindings)
};

MtResult controls_init(Controls *c, uint64_t start_ns) {
  *c = (Controls){.last_ns = start_ns};
  mt_replay_init(&c->replay, UINT64_C(0x594f52554e474532));
  MtResult result = mt_input_create(STEP_NS, &c->input);
  for (unsigned i = 0; result == MT_SUCCESS && i < BINDINGS; ++i)
    result = mt_input_bind(c->input, bindings[i].key, bindings[i].action);
  for (unsigned i = 0; result == MT_SUCCESS && i < PAD_BINDINGS; ++i)
    result = mt_input_bind_gamepad(c->input, pad_bindings[i].button,
                                   pad_bindings[i].action);
  return result;
}

void controls_shutdown(Controls *c) {
  if (!c)
    return;
  mt_replay_free(&c->replay);
  mt_input_destroy(c->input);
  c->input = NULL;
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
  if (i == BINDINGS || (bindings[i].no_repeat && repeat) || c->paused)
    return MT_SUCCESS;
  if (c->count == CAPACITY)
    return MT_ERROR_OUT_OF_MEMORY;
  uint64_t time = game_time(c, time_ns);
  MtResult result = mt_input_push(c->input, (MtKeyEvent){time, key, true});
  if (result != MT_SUCCESS)
    return result;
  result = mt_input_push(c->input, (MtKeyEvent){time, key, false});
  if (result != MT_SUCCESS)
    return result;
  (void)mt_replay_push(&c->replay, (MtKeyEvent){time, key, true});
  c->order[(c->head + c->count) % CAPACITY] = bindings[i].action;
  ++c->count;
  return MT_SUCCESS;
}

MtResult controls_gamepad_connect(Controls *c, uint32_t device_id) {
  if (!c || !c->input || device_id == 0)
    return MT_ERROR_INVALID_ARGUMENT;
  return mt_input_gamepad_connect(c->input, device_id);
}

MtResult controls_gamepad_disconnect(Controls *c, uint32_t device_id,
                                     uint64_t time_ns) {
  if (!c || !c->input || device_id == 0)
    return MT_ERROR_INVALID_ARGUMENT;
  if (!mt_input_gamepad_connected(c->input, device_id))
    return MT_SUCCESS;
  return mt_input_gamepad_disconnect(
      c->input, (MtGamepadDisconnect){device_id, game_time(c, time_ns)});
}

MtResult controls_gamepad(Controls *c, uint32_t device_id,
                          MtGamepadButton button, uint64_t time_ns) {
  if (!c || !c->input)
    return MT_ERROR_INVALID_ARGUMENT;
  unsigned i = 0;
  while (i < PAD_BINDINGS && pad_bindings[i].button != button)
    ++i;
  if (i == PAD_BINDINGS || c->paused)
    return MT_SUCCESS;
  if (!mt_input_gamepad_connected(c->input, device_id)) {
    MtResult reg = mt_input_gamepad_connect(c->input, device_id);
    if (reg != MT_SUCCESS)
      return reg;
  }
  if (c->count == CAPACITY)
    return MT_ERROR_OUT_OF_MEMORY;
  uint64_t time = game_time(c, time_ns);
  MtResult result = mt_input_push_gamepad(
      c->input, (MtGamepadEvent){time, device_id, button, true});
  if (result != MT_SUCCESS)
    return result;
  result = mt_input_push_gamepad(
      c->input, (MtGamepadEvent){time, device_id, button, false});
  if (result != MT_SUCCESS)
    return result;
  c->order[(c->head + c->count) % CAPACITY] = pad_bindings[i].action;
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
      else if (action == MENU)
        toggle_menu(game);
      else if (action == RESET)
        reset_mission(game);
      else if (action == FILTER)
        cycle_speed_filter(game);
      else if (action >= M1 && action <= M6 && game->sandbox_mode &&
               !game->menu)
        sandbox_set_tool(game, (int)(action - M1));
      else if (action >= M1 && action <= M12)
        select_mission(game, (int)(action - M1));
      else if (action == LANG)
        toggle_language(game);
      else if (action == COLOR)
        toggle_color_mode(game);
      else if (action == GRAV)
        cycle_gravity(game);
      else if (action == WIND)
        cycle_wind(game);
      else if (action == REPLAY)
        replay_last_shot(game);
      else if (action == CSV)
        game_export_csv(game, "yorunge_deney.csv");
      else if (action == GUIDE)
        toggle_guide(game);
      else if (action == ENDLESS)
        start_endless(game, 0);
      else if (action == DAILY)
        start_daily(game, 0);
      else if (action == SANDBOX)
        start_sandbox(game);
      else if (action == WELL_SIGN)
        sandbox_toggle_well_sign(game);
      else if (action == SB_CLEAR)
        sandbox_clear_obstacles(game);
      else
        adjust(game, (action == RIGHT) - (action == LEFT),
               (action == UP) - (action == DOWN));
    }
    if (tick_world(game, (double)STEP_NS * 1e-9))
      dirty = true;
  }
  return dirty;
}

bool controls_save_replay(const Controls *c, const char *path) {
  if (!c || !path || !path[0])
    return false;
  return mt_replay_save(&c->replay, path) == MT_SUCCESS;
}

bool controls_replay_file(const char *path, Game *out_game,
                          size_t *out_events) {
  if (!path || !path[0] || !out_game)
    return false;
  MtReplayLog log = {0};
  if (mt_replay_load(path, &log) != MT_SUCCESS)
    return false;
  Controls sim = {0};
  if (controls_init(&sim, 0) != MT_SUCCESS) {
    mt_replay_free(&log);
    return false;
  }
  Game g = game_start();
  uint64_t now = 0;
  for (size_t i = 0; i < log.count; ++i) {
    const uint64_t t = log.events[i].time_ns;
    while (now + MAX_FRAME_NS < t) {
      now += MAX_FRAME_NS;
      controls_frame(&sim, &g, now, false);
    }
    if (controls_key(&sim, (SDL_Keycode)log.events[i].key, false, t) !=
        MT_SUCCESS) {
      controls_shutdown(&sim);
      mt_replay_free(&log);
      return false;
    }
    if (t > now) {
      now = t;
      controls_frame(&sim, &g, now, false);
    }
  }
  for (int i = 0; i < 80; ++i) {
    now += MAX_FRAME_NS;
    controls_frame(&sim, &g, now, false);
  }
  *out_game = g;
  if (out_events)
    *out_events = log.count;
  controls_shutdown(&sim);
  mt_replay_free(&log);
  return true;
}
