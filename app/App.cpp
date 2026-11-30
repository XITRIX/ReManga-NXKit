#include "App.hpp"
#include "Classes/Utils/Image.h"
#include "Core/PortableSymbols.h"
#include "Utils/Properties.h"
#include "ui/Screens.hpp"
#ifdef PLATFORM_SWITCH2
#include "platforms/switch2/Typography.hpp"
#endif
#include <SDL3/SDL.h>
#include <cstdlib>
#include <romfs/romfs.hpp>
namespace ReManga {
bool App::applicationDidFinishLaunchingWithOptions(
    NXKit::UIApplication *, std::map<std::string, std::any>) {
  NXKit::registerUIKitViews();
  int windowCount = 0;
  auto windows = SDL_GetWindows(&windowCount);
  for (int i = 0; i < windowCount; ++i)
    SDL_SetWindowTitle(windows[i], "ReManga");
  SDL_free(windows);
  DEFAULT_ROMFS_REGISTRATION
#ifdef PLATFORM_SWITCH2
  installSwitch2Typography();
#endif
  registerPortableSymbols();
  Image::assetResolver = [](const auto &name, auto traits) {
    if (name == "ReManga")
      return NXKit::UIImage::fromRes("icons/remanga.png", 3);
    if (name == "NewManga")
      return NXKit::UIImage::fromRes(
          traits && traits->userInterfaceStyle() ==
                        NXKit::UIUserInterfaceStyle::dark
              ? "icons/NewManga-Dark.png"
              : "icons/newmanga.png",
          3);
    return std::shared_ptr<NXKit::UIImage>{};
  };
  char *path = SDL_GetPrefPath("XITRIX", "ReManga-NXKit");
  if (!path)
    throw std::runtime_error("Не удалось открыть хранилище приложения");
  // Some SDL backends return the launch directory instead of a unique app
  // directory. Add an app-owned leaf on every platform to prevent collisions.
  auto storage = std::filesystem::path(path) / "ReManga-NXKit";
  // Capture runs use an isolated, initially unauthenticated profile. Reading a
  // chapter in one scenario must not populate another scenario's History.
  if (!capture.empty())
    storage /= "capture-" + capture;
  services = std::make_shared<Services>(storage);
  SDL_free(path);
  window = NXKit::new_shared<NXKit::UIWindow>();
  Properties::shared().configure(services);
  window->setTintColor(Properties::shared().tintColor.value());
  auto root = makeRoot(services);
  window->setRootViewController(root);
  window->makeKeyAndVisible();
  if (smoke)
    startSmoke(services, root);
  else if (!capture.empty())
    startCapture(services, root, capture);
  return true;
}
} // namespace ReManga
