#include "App.hpp"
#include <SDL3/SDL_main.h>
#include <UIApplicationMain.h>
#include <string_view>
#ifdef PLATFORM_SWITCH2
#include "platforms/switch2/ShaderBakeRequest.hpp"
#include <cstdio>
#include <exception>
#include <switch.h>
#endif

namespace {
int runApplication(int argc, char **argv) {
  auto app = std::make_shared<ReManga::App>();
#ifdef PLATFORM_SWITCH2
  app->shaderBakeDirectory = ReManga::consumeShaderBakeRequest();
  const auto mountResult = romfsInit();
  if (R_FAILED(mountResult))
    std::fprintf(stderr, "ReManga: RomFS mount failed (0x%x)\n", mountResult);
  struct RomFSMount {
    bool mounted;
    ~RomFSMount() { if (mounted) romfsExit(); }
  } romfs{R_SUCCEEDED(mountResult)};
#endif
  for (int i = 1; i < argc; ++i)
    if (std::string_view(argv[i]).starts_with("--capture="))
      app->capture = std::string(argv[i]).substr(10);
    else if (std::string_view(argv[i]) == "--smoke")
      app->smoke = true;
  const auto status = NXKit::UIApplicationMain(app);
#ifdef PLATFORM_SWITCH2
  if (!app->shaderBakeDirectory.empty())
    std::fprintf(stderr, "NXKIT_SHADER_COVERAGE_EXIT %d\n", status);
#endif
  return status;
}
} // namespace

int main(int argc, char **argv) {
#ifdef PLATFORM_SWITCH2
  if (std::freopen("sdmc:/switch/ReManga-startup.log", "w", stderr)) {
    std::setvbuf(stderr, nullptr, _IONBF, 0);
    std::fputs("ReManga: entered main\n", stderr);
  }
  try {
    const auto result = runApplication(argc, argv);
    std::fprintf(stderr, "ReManga: UIApplicationMain returned %d\n", result);
    return result;
  } catch (const std::exception &error) {
    std::fprintf(stderr, "ReManga: %s\n", error.what());
    return 1;
  }
#else
  return runApplication(argc, argv);
#endif
}
