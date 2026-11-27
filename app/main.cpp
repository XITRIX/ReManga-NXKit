#include "App.hpp"
#include <SDL3/SDL_main.h>
#include <UIApplicationMain.h>
#include <string_view>
int main(int argc, char **argv) {
  auto app = std::make_shared<ReManga::App>();
  for (int i = 1; i < argc; ++i)
    if (std::string_view(argv[i]).starts_with("--capture="))
      app->capture = std::string(argv[i]).substr(10);
    else if (std::string_view(argv[i]) == "--smoke")
      app->smoke = true;
  return NXKit::UIApplicationMain(app);
}
