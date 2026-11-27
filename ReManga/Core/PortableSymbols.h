#pragma once
#include <UIKit.h>
namespace ReManga {
inline void registerPortableSymbols() {
  NXKit::UIImage::setPortableSystemSymbolProvider(
      [](const auto &name, const auto &configuration,
         NXKit::NXFloat) -> std::shared_ptr<NXKit::UIImage> {
        try {
          auto image = NXKit::UIImage::fromRes("icons/" + name + ".png", 1);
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
