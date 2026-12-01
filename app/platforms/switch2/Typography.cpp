#include "Typography.hpp"

#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_stdinc.h>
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
    // SkData's filename API maps the file, which Horizon does not support.
    size_t size = 0;
    auto *bytes = SDL_LoadFile(path, &size);
    if (!bytes) {
      SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Could not load %s: %s", path,
                  SDL_GetError());
      return;
    }
    fonts.push_back(SkData::MakeWithProc(bytes, size, [](const void *data, void *) {
      SDL_free(const_cast<void *>(data));
    }, nullptr));
  }
  context->setPreferredFonts(std::move(fonts));
  SDL_Log("ReManga: active label font is %s", context->getDefaultFontFamilyName().c_str());
}
