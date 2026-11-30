#pragma once
#include <UIColor.h>
#include "include/core/SkImage.h"
#include <optional>
namespace ReManga {
struct UIImageColors {
  NXKit::UIColor background, primary, secondary, detail;
};
std::optional<UIImageColors>
getColors(const sk_sp<SkImage> &image, NXKit::NXFloat displayScale);
} // namespace ReManga
