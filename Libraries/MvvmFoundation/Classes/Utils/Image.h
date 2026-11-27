#pragma once
#include <UIImageView.h>
namespace ReManga {
// C++ translation of MvvmFoundation Image. The consumer supplies asset-catalog
// lookup; tint remains semantic on the UIImageView instead of baking pixels.
struct Image {
  enum class Variant { local, system, remote };
  Variant variant;
  std::string name;
  std::optional<NXKit::UIColor> tint;
  using AssetResolver = std::function<std::shared_ptr<NXKit::UIImage>(
      const std::string &, std::shared_ptr<NXKit::UITraitCollection>)>;
  inline static AssetResolver assetResolver;
  static Image local(std::string name) {
    return {Variant::local, std::move(name)};
  }
  static Image system(std::string name) {
    return {Variant::system, std::move(name)};
  }
  static Image remote(std::string url) {
    return {Variant::remote, std::move(url)};
  }
  Image with(NXKit::UIColor color) const {
    auto result = *this;
    result.tint = color;
    return result;
  }
  void setImage(const std::shared_ptr<NXKit::UIImageView> &view) const {
    auto image = variant == Variant::system
                     ? NXKit::UIImage::systemImageNamed(name)
                 : variant == Variant::local && assetResolver
                     ? assetResolver(name, view->traitCollection())
                     : nullptr;
    if (image && tint)
      image->setRenderModeAsTemplate(true);
    view->setTintColor(tint);
    view->setImage(image);
  }
};
} // namespace ReManga
