#include "view.h"
#ifdef YORUNGE_MATHOT
#include "controls/controls.h"
#include <mathot/mathot.h>
#include <stdio.h>
#endif
#include <vulkan/vulkan.h>

#ifndef YORUNGE_MATHOT
static void key(Game *g, SDL_Keycode code, bool repeat) {
  switch (code) {
  case SDLK_LEFT:
    adjust(g, -1, 0);
    break;
  case SDLK_RIGHT:
    adjust(g, 1, 0);
    break;
  case SDLK_UP:
    adjust(g, 0, 1);
    break;
  case SDLK_DOWN:
    adjust(g, 0, -1);
    break;
  case SDLK_RETURN:
  case SDLK_SPACE:
    if (!repeat)
      launch(g);
    break;
  }
}

#endif

typedef struct {
  bool smoke;
#ifdef YORUNGE_MATHOT
  Controls controls;
#endif
} Loop;

static bool run(SDL_Window *window, SDL_Renderer *renderer,
                SDL_Texture *texture, Loop *loop) {
  const bool smoke = loop->smoke;
#ifdef YORUNGE_MATHOT
  Controls *controls = &loop->controls;
#endif
  VkPhysicalDevice gpu = SDL_GetPointerProperty(
      SDL_GetRendererProperties(renderer),
      SDL_PROP_RENDERER_VULKAN_PHYSICAL_DEVICE_POINTER, NULL);
  if (!gpu)
    return SDL_SetError("Vulkan fiziksel aygıtı bulunamadı");
  VkPhysicalDeviceProperties props;
  vkGetPhysicalDeviceProperties(gpu, &props);
  SDL_Log("Vulkan %u.%u | %s", VK_API_VERSION_MAJOR(props.apiVersion),
          VK_API_VERSION_MINOR(props.apiVersion), props.deviceName);
  if (!SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT,
                                        SDL_LOGICAL_PRESENTATION_LETTERBOX))
    return false;
  Game game = game_start();
#ifndef YORUNGE_MATHOT
  Uint64 last = SDL_GetTicksNS();
#endif
  bool dirty = true;
  int frames = 0;
  while (true) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT ||
          (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE))
        return !smoke;
#ifdef YORUNGE_MATHOT
      if (!smoke && event.type == SDL_EVENT_KEY_DOWN &&
          controls_key(controls, event.key.key, event.key.repeat,
                       event.key.timestamp) != MT_SUCCESS)
        return SDL_SetError("Girdi kuyruğu güncellenemedi");
#else
      if (event.type == SDL_EVENT_KEY_DOWN)
        key(&game, event.key.key, event.key.repeat);
#endif
      dirty = true;
    }
#ifdef YORUNGE_MATHOT
    if (smoke) {
      if (frames == 1 && controls_key(controls, SDLK_SPACE, false,
                                      controls->last_ns) != MT_SUCCESS)
        return SDL_SetError("Deneme atışı başlatılamadı");
      // Üç sunumda da gerçek 10 ms adımlarını kullan.
      for (int i = 0; i < (frames == 1 ? 10 : frames == 2 ? 60 : 0); ++i)
        dirty |= controls_frame(controls, &game, controls->last_ns + 50000000,
                                false);
      if ((frames == 1 && game.state != FLIGHT) ||
          (frames == 2 && game.count != 1))
        return SDL_SetError("Deneme atışı doğrulanamadı");
    } else {
      bool minimized = (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED) != 0;
      dirty |= controls_frame(controls, &game, SDL_GetTicksNS(), minimized);
      if (minimized) {
        SDL_Delay(80);
        continue;
      }
    }
#else
    if (!smoke && (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)) {
      SDL_Delay(80);
      continue;
    }
    Uint64 now = SDL_GetTicksNS();
    double dt = SDL_min((double)(now - last) * 1e-9, 0.05);
    last = now;
    if (smoke && frames == 1)
      launch(&game);
    if (game.state == FLIGHT) {
      advance(&game, smoke ? (frames == 1 ? 0.5 : 3) : dt);
      dirty = true;
    }
#endif
    if (!dirty) {
      SDL_Delay(16);
      continue;
    }
    dirty = false;
    if (!view_draw(renderer, texture, &game) || !SDL_RenderPresent(renderer))
      return false;
    if (smoke && ++frames == 3)
      return true;
    SDL_Delay(16);
  }
}

int main(int argc, char **argv) {
#ifdef YORUNGE_MATHOT
  if (argc == 2 && SDL_strcmp(argv[1], "--engine-version") == 0) {
    printf("mathot %s\n", mt_version());
    return 0;
  }
  SDL_Log("mathot %s", mt_version());
#endif
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("%s", SDL_GetError());
    return 1;
  }
  SDL_Window *window = SDL_CreateWindow(
      "Yörünge Lab", WIDTH, HEIGHT,
      SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
  SDL_Renderer *renderer = window ? SDL_CreateRenderer(window, "vulkan") : NULL;
  SDL_Texture *texture =
      renderer ? SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                   SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT)
               : NULL;
  Loop loop = {.smoke = argc == 2 && SDL_strcmp(argv[1], "--smoke") == 0};
  bool ok = texture != NULL;
#ifdef YORUNGE_MATHOT
  if (ok && controls_init(&loop.controls, SDL_GetTicksNS()) != MT_SUCCESS)
    ok = SDL_SetError("Girdi eşleyicisi oluşturulamadı");
#endif
  if (ok)
    ok = run(window, renderer, texture, &loop);
#ifdef YORUNGE_MATHOT
  mt_input_destroy(loop.controls.input);
#endif
  if (!ok)
    SDL_Log("Hata: %s", SDL_GetError());
  if (texture)
    SDL_DestroyTexture(texture);
  if (renderer)
    SDL_DestroyRenderer(renderer);
  if (window)
    SDL_DestroyWindow(window);
  SDL_Quit();
  return ok ? 0 : 1;
}
