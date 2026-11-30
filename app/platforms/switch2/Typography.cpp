#include "Typography.hpp"

#include <SDL3/SDL_log.h>
#include <platforms/switch/SkiaCtx_switch.h>
#include "include/core/SkData.h"

void ReManga::installSwitch2Typography() {
  const auto context = std::dynamic_pointer_cast<NXKit::SkiaCtx_switch>(NXKit::SkiaCtx::main());
  if (!context)
    return;

  const char *paths[] = {
      "romfs:/fonts/Inter-Regular.ttf",
      "romfs:/fonts/Inter-Medium.ttf",
      "romfs:/fonts/Inter-SemiBold.ttf",
      "romfs:/fonts/Inter-Bold.ttf",
  };
  std::vector<sk_sp<SkData>> fonts;
  for (const auto *path : paths) {
    auto font = SkData::MakeFromFileName(path);
    if (!font) {
      SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Could not load %s", path);
      return;
    }
    fonts.push_back(std::move(font));
  }
  context->setPreferredFonts(std::move(fonts));
}
