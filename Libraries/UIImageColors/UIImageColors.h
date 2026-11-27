#pragma once
#include <UIColor.h>
#include <UIImage.h>
#include <optional>
namespace ReManga {
struct UIImageColors {
  NXKit::UIColor background, primary, secondary, detail;
};
std::optional<UIImageColors>
getColors(const std::shared_ptr<NXKit::UIImage> &image);
} // namespace ReManga
