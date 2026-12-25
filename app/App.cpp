#include "App.hpp"
#ifdef REMANGA_SWIPE_COMPARISON
#include <SwipeSample.hpp>
#include <UpdateSample.hpp>
#endif
#include "Classes/Utils/Image.h"
#include "Core/PortableSymbols.h"
#include "Utils/Properties.h"
#include "ui/Screens.hpp"
#ifdef PLATFORM_SWITCH2
#include "platforms/switch2/Typography.hpp"
#include "ui/ShaderBake.hpp"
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
#ifdef PLATFORM_SWITCH2
  if (!shaderBakeDirectory.empty())
    services = std::make_shared<Services>(shaderBakeDirectory / "fixture",
        [](const HTTPRequest &request) { return shaderBakeFixture(request.url); }, false);
  else
#endif
  {
    char *path = SDL_GetPrefPath("XITRIX", "ReManga-NXKit");
    if (!path)
      throw std::runtime_error("Не удалось открыть хранилище приложения");
    // Some SDL backends return the launch directory instead of a unique app
    // directory. Add an app-owned leaf on every platform to prevent collisions.
    auto storage = std::filesystem::path(path) / "ReManga-NXKit";
    SDL_free(path);
    // Capture runs must not populate another scenario's History.
    if (!capture.empty())
      storage /= "capture-" + capture;
    services = std::make_shared<Services>(storage, requestHTTPS, capture.empty() && !smoke);
  }
  window = NXKit::new_shared<NXKit::UIWindow>();
  Properties::shared().configure(services);
  window->setTintColor(Properties::shared().tintColor.value());
#ifdef REMANGA_SWIPE_COMPARISON
  if (capture == "update-comparison") {
    window->setRootViewController(NXKit::new_shared<UpdateComparison::Sample>());
    window->makeKeyAndVisible();
    return true;
  }
  if (capture == "swipe-comparison") {
    window->setRootViewController(NXKit::new_shared<SwipeComparison::Sample>());
    window->makeKeyAndVisible();
    return true;
  }
#endif
  auto root = makeRoot(services);
  window->setRootViewController(root);
  window->makeKeyAndVisible();
  services->refreshAccount();
#ifdef PLATFORM_SWITCH2
  if (!shaderBakeDirectory.empty())
    startShaderBake(services, root);
  else
#endif
  if (smoke)
    startSmoke(services, root);
  else if (!capture.empty())
    startCapture(services, root, capture);
  return true;
}
} // namespace ReManga
