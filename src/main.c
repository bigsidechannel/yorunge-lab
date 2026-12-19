#include "view.h"
#include <vulkan/vulkan.h>

static void key(Game *game, SDL_Keycode code) {
  switch (code) {
  case SDLK_UP:
    game_apply(game, UP);
    break;
  case SDLK_DOWN:
    game_apply(game, DOWN);
    break;
  case SDLK_LEFT:
    game_apply(game, LEFT);
    break;
  case SDLK_RIGHT:
    game_apply(game, RIGHT);
    break;
  case SDLK_R:
    game_apply(game, RESET);
    break;
  case SDLK_RETURN:
    game_apply(game, NEXT);
    break;
  }
}

static bool run(SDL_Window *window, SDL_Renderer *renderer, bool smoke) {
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
  Game game = {0};
  int frames = 0;
  while (true) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT ||
          (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE))
        return !smoke;
      if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat)
        key(&game, event.key.key);
    }
    if (!smoke && (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)) {
      SDL_Delay(80);
      continue;
    }
    if (!view_draw(renderer, &game) || !SDL_RenderPresent(renderer))
      return false;
    if (smoke && ++frames == 3)
      return true;
    SDL_Delay(16);
  }
}

int main(int argc, char **argv) {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("%s", SDL_GetError());
    return 1;
  }
  SDL_Window *window = SDL_CreateWindow(
      "Matematik | Koordinat", WIDTH, HEIGHT,
      SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
  SDL_Renderer *renderer = window ? SDL_CreateRenderer(window, "vulkan") : NULL;
  bool ok = renderer && run(window, renderer,
                            argc == 2 && SDL_strcmp(argv[1], "--smoke") == 0);
  if (!ok)
    SDL_Log("Hata: %s", SDL_GetError());
  if (renderer)
    SDL_DestroyRenderer(renderer);
  if (window)
    SDL_DestroyWindow(window);
  SDL_Quit();
  return ok ? 0 : 1;
}
