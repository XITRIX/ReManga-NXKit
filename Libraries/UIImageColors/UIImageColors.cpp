// C++ translation of jathu/UIImageColors. See LICENSE in this directory.
// Copyright Jathu Satkunarajah; based on Panic's Cocoa algorithm.
#include "UIImageColors.h"
#include "include/core/SkCanvas.h"
#include "include/core/SkPixmap.h"
#include "include/core/SkSurface.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <unordered_map>
using namespace NXKit;
namespace ReManga {
namespace {
struct RGB {
  double r, g, b;
  static constexpr int key(int red, int green, int blue) {
    return (red << 16) | (green << 8) | blue;
  }
  int key() const { return key(int(r), int(g), int(b)); }
  static RGB from(int key) {
    return {double((key >> 16) & 255), double((key >> 8) & 255),
            double(key & 255)};
  }
  bool dark() const { return .2126 * r + .7152 * g + .0722 * b < 127.5; }
  bool blackOrWhite() const {
    return (r > 232 && g > 232 && b > 232) || (r < 23 && g < 23 && b < 23);
  }
  bool distinct(RGB o) const {
    return (std::abs(r - o.r) > 63.75 || std::abs(g - o.g) > 63.75 ||
            std::abs(b - o.b) > 63.75) &&
           !(std::abs(r - g) < 7.65 && std::abs(r - b) < 7.65 &&
             std::abs(o.r - o.g) < 7.65 && std::abs(o.r - o.b) < 7.65);
  }
  bool contrasting(RGB o) const {
    auto a = .2126 * r + .7152 * g + .0722 * b + 12.75,
         c = .2126 * o.r + .7152 * o.g + .0722 * o.b + 12.75;
    return std::max(a, c) / std::min(a, c) > 1.6;
  }
  RGB saturated(double minimum) const {
    auto red = r / 255, green = g / 255, blue = b / 255;
    auto v = std::max({red, green, blue}),
         chroma = v - std::min({red, green, blue});
    auto saturation = v == 0 ? 0 : chroma / v;
    if (minimum <= saturation)
      return *this;
    double h = chroma == 0  ? 0
               : red == v   ? std::fmod((green - blue) / chroma, 6)
               : green == v ? 2 + (blue - red) / chroma
                            : 4 + (red - green) / chroma;
    if (h < 0)
      h += 6;
    chroma = v * minimum;
    auto x = chroma * (1 - std::abs(std::fmod(h, 2) - 1));
    double rr = 0, gg = 0, bb = 0;
    if (h <= 1) {
      rr = chroma;
      gg = x;
    } else if (h <= 2) {
      rr = x;
      gg = chroma;
    } else if (h <= 3) {
      gg = chroma;
      bb = x;
    } else if (h <= 4) {
      gg = x;
      bb = chroma;
    } else if (h <= 5) {
      rr = x;
      bb = chroma;
    } else {
      rr = chroma;
      bb = x;
    }
    auto m = v - chroma;
    return {std::floor((rr + m) * 255), std::floor((gg + m) * 255),
            std::floor((bb + m) * 255)};
  }
  UIColor color() const {
    return UIColor(static_cast<unsigned char>(r), static_cast<unsigned char>(g),
                   static_cast<unsigned char>(b));
  }
};
} // namespace
std::optional<UIImageColors> getColors(const sk_sp<SkImage> &image,
                                       NXFloat displayScale) {
  if (!image || image->width() <= 0 || image->height() <= 0)
    return {};
  const auto factor = 250 * displayScale / std::max(image->width(), image->height());
  const int width = std::max(1, int(image->width() * factor)),
            height = std::max(1, int(image->height() * factor));
  auto surface = SkSurfaces::Raster(SkImageInfo::MakeN32Premul(width, height));
  if (!surface) return {};
  surface->getCanvas()->clear(SK_ColorTRANSPARENT);
  surface->getCanvas()->drawImageRect(image, SkRect::MakeWH(width, height),
                                      SkSamplingOptions(SkFilterMode::kLinear));
  SkPixmap pixels;
  if (!surface->peekPixels(&pixels))
    return {};
  std::unordered_map<int, int> counts;
  for (int y = 0; y < height; ++y)
    for (int x = 0; x < width; ++x) {
      auto c = pixels.getColor(x, y);
      if (SkColorGetA(c) >= 127)
        ++counts[RGB::key(SkColorGetR(c), SkColorGetG(c), SkColorGetB(c))];
    }
  struct RankedColor {
    int color;
    int frequency;
    int sourceColor;
  };
  std::vector<RankedColor> sorted;
  const auto order = [](const RankedColor &a, const RankedColor &b) {
    // Preserve ascending source RGB order for ties, including after saturation.
    if (a.frequency == b.frequency)
      return a.sourceColor < b.sourceColor;
    return a.frequency > b.frequency;
  };
  for (const auto &[color, frequency] : counts)
    if (frequency > int(height * .01))
      sorted.push_back({color, frequency, color});
  std::sort(sorted.begin(), sorted.end(), order);
  auto edge = sorted.empty() ? RankedColor{0, 1, 0} : sorted.front();
  if (RGB::from(edge.color).blackOrWhite())
    for (size_t i = 1; i < sorted.size(); ++i) {
      if (double(sorted[i].frequency) / edge.frequency <= .3)
        break;
      if (!RGB::from(sorted[i].color).blackOrWhite()) {
        edge = sorted[i];
        break;
      }
    }
  std::array<int, 4> proposed = {edge.color, -1, -1, -1};
  const auto background = RGB::from(edge.color);
  const auto darkText = !background.dark();
  sorted.clear();
  for (const auto &[sourceColor, frequency] : counts) {
    auto rgb = RGB::from(sourceColor).saturated(.15);
    if (rgb.dark() == darkText) {
      const auto color = rgb.key();
      const auto found = counts.find(color);
      sorted.push_back({color, found == counts.end() ? 0 : found->second, sourceColor});
    }
  }
  std::sort(sorted.begin(), sorted.end(), order);
  for (const auto &candidate : sorted) {
    auto color = RGB::from(candidate.color);
    if (proposed[1] == -1) {
      if (color.contrasting(background))
        proposed[1] = candidate.color;
    } else if (proposed[2] == -1) {
      if (color.contrasting(background) &&
          RGB::from(proposed[1]).distinct(color))
        proposed[2] = candidate.color;
    } else if (proposed[3] == -1 && color.contrasting(background) &&
               RGB::from(proposed[1]).distinct(color) &&
               RGB::from(proposed[2]).distinct(color)) {
      proposed[3] = candidate.color;
      break;
    }
  }
  for (size_t i = 1; i < 4; ++i)
    if (proposed[i] == -1)
      proposed[i] = background.dark() ? RGB::key(255, 255, 255) : 0;
  return UIImageColors{
      RGB::from(proposed[0]).color(), RGB::from(proposed[1]).color(),
      RGB::from(proposed[2]).color(), RGB::from(proposed[3]).color()};
}
} // namespace ReManga
