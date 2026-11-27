// C++ translation of jathu/UIImageColors. See LICENSE in this directory.
// Copyright Jathu Satkunarajah; based on Panic's Cocoa algorithm.
#include "UIImageColors.h"
#include "include/core/SkBitmap.h"
#include "include/core/SkCanvas.h"
#include "include/core/SkSurface.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
using namespace NXKit;
namespace ReManga {
namespace {
struct RGB {
  double r, g, b;
  int key() const { return int(r) * 1000000 + int(g) * 1000 + int(b); }
  static RGB from(int key) {
    return {double(key / 1000000), double((key / 1000) % 1000),
            double(key % 1000)};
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
std::optional<UIImageColors> getColors(const std::shared_ptr<UIImage> &image) {
  if (!image || !image->cgImage() || image->size().width <= 0 ||
      image->size().height <= 0)
    return {};
  const auto scale = SkiaCtx::main() ? SkiaCtx::main()->getScaleFactor() : 1;
  const auto size = image->size();
  const auto factor = 250 * scale / std::max(size.width, size.height);
  const int width = std::max(1, int(size.width * factor)),
            height = std::max(1, int(size.height * factor));
  auto surface = SkSurfaces::Raster(SkImageInfo::MakeN32Premul(width, height));
  surface->getCanvas()->clear(SK_ColorTRANSPARENT);
  surface->getCanvas()->drawImageRect(image->cgImage()->pointee,
                                      SkRect::MakeWH(width, height),
                                      SkSamplingOptions(SkFilterMode::kLinear));
  SkBitmap pixels;
  pixels.allocN32Pixels(width, height);
  if (!surface->readPixels(pixels, 0, 0))
    return {};
  std::map<int, int> counts;
  for (int x = 0; x < width; ++x)
    for (int y = 0; y < height; ++y) {
      auto c = pixels.getColor(x, y);
      if (SkColorGetA(c) >= 127)
        ++counts[int(SkColorGetR(c)) * 1000000 + int(SkColorGetG(c)) * 1000 +
                 int(SkColorGetB(c))];
    }
  using Count = std::pair<int, int>;
  std::vector<Count> sorted;
  const auto order = [](const Count &a, const Count &b) {
    return a.second > b.second;
  };
  for (const auto &pair : counts)
    if (pair.second > int(height * .01))
      sorted.push_back(pair);
  std::stable_sort(sorted.begin(), sorted.end(), order);
  Count edge = sorted.empty() ? Count{0, 1} : sorted.front();
  if (RGB::from(edge.first).blackOrWhite())
    for (size_t i = 1; i < sorted.size(); ++i) {
      if (double(sorted[i].second) / edge.second <= .3)
        break;
      if (!RGB::from(sorted[i].first).blackOrWhite()) {
        edge = sorted[i];
        break;
      }
    }
  std::array<int, 4> proposed = {edge.first, -1, -1, -1};
  const auto background = RGB::from(edge.first);
  const auto darkText = !background.dark();
  sorted.clear();
  for (const auto &pair : counts) {
    auto rgb = RGB::from(pair.first).saturated(.15);
    if (rgb.dark() == darkText) {
      auto found = counts.find(rgb.key());
      sorted.emplace_back(rgb.key(), found == counts.end() ? 0 : found->second);
    }
  }
  std::stable_sort(sorted.begin(), sorted.end(), order);
  for (auto pair : sorted) {
    auto color = RGB::from(pair.first);
    if (proposed[1] == -1) {
      if (color.contrasting(background))
        proposed[1] = pair.first;
    } else if (proposed[2] == -1) {
      if (color.contrasting(background) &&
          RGB::from(proposed[1]).distinct(color))
        proposed[2] = pair.first;
    } else if (proposed[3] == -1 && color.contrasting(background) &&
               RGB::from(proposed[1]).distinct(color) &&
               RGB::from(proposed[2]).distinct(color)) {
      proposed[3] = pair.first;
      break;
    }
  }
  for (size_t i = 1; i < 4; ++i)
    if (proposed[i] == -1)
      proposed[i] = background.dark() ? 255255255 : 0;
  return UIImageColors{
      RGB::from(proposed[0]).color(), RGB::from(proposed[1]).color(),
      RGB::from(proposed[2]).color(), RGB::from(proposed[3]).color()};
}
} // namespace ReManga
