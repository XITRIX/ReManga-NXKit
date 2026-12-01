#pragma once
#include <UIKit.h>
#include <romfs/romfs.hpp>
#include <unordered_set>
namespace ReManga {
inline void registerPortableSymbols() {
  NXKit::UIImage::setPortableSystemSymbolProvider(
      [](const auto &name, const auto &configuration,
         NXKit::NXFloat) -> std::shared_ptr<NXKit::UIImage> {
        static const auto icons = [] {
          const auto paths = romfs::list("icons");
          return std::unordered_set<std::filesystem::path>(paths.begin(), paths.end());
        }();
        const auto path = "icons/" + name + ".png";
        if (!icons.contains(path))
          return nullptr;
        try {
          auto image = NXKit::UIImage::fromRes(path, 1);
          if (!image)
            return image;
          const auto pointSize = configuration.pointSize().value_or(17);
          auto sized = std::make_shared<NXKit::UIImage>(
              image->cgImage(), image->size().width / pointSize);
          sized->setRenderModeAsTemplate(true);
          return sized;
        } catch (const std::exception &) {
          return nullptr;
        }
      });
}
} // namespace ReManga
