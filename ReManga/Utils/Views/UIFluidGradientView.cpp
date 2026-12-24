// FluidGradient motion/composition port; see Libraries/FluidGradient/LICENSE.
#include "UIFluidGradientView.h"
#include "include/core/SkImage.h"
#include "include/core/SkShader.h"
#include "include/core/SkSurface.h"
#include "include/effects/SkGradient.h"
#include "include/effects/SkImageFilters.h"
#include <CADisplayLink.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <random>
using namespace NXKit;
namespace ReManga {
namespace {
void drawBlurredGradient(SkCanvas &canvas, const SkRect &rect, SkPaint paint,
                         NXFloat radius) {
  const auto matrix = canvas.getTotalMatrix();
  const auto scaleX = std::abs(matrix.getScaleX());
  const auto scaleY = std::abs(matrix.getScaleY());
  if (matrix.isScaleTranslate() && scaleX > 0 && scaleY > 0) {
    // Match SkBlurImageFilter's device-space sigma limit before changing the
    // raster scale. The broad kernel has no display-resolution detail.
    constexpr float maxDeviceSigma = 532.f;
    const auto sigmaX = std::min<float>(radius, maxDeviceSigma / scaleX);
    const auto sigmaY = std::min<float>(radius, maxDeviceSigma / scaleY);
    const auto sampleScale = std::clamp(24.f / std::min(sigmaX, sigmaY), .25f, 1.f);
    if (sampleScale < std::min(scaleX, scaleY)) {
      const auto pixels = SkISize::Make(std::ceil(rect.width() * sampleScale),
                                       std::ceil(rect.height() * sampleScale));
      const auto imageInfo = canvas.imageInfo().makeDimensions(pixels)
                                 .makeAlphaType(kPremul_SkAlphaType);
      if (const auto surface = canvas.makeSurface(imageInfo)) {
        auto *source = surface->getCanvas();
        source->clear(SK_ColorTRANSPARENT);
        source->scale(pixels.width() / rect.width(), pixels.height() / rect.height());
        paint.setImageFilter(SkImageFilters::Blur(sigmaX, sigmaY, nullptr));
        source->drawRect(rect, paint);
        if (const auto image = surface->makeImageSnapshot()) {
          canvas.drawImageRect(image, rect, SkSamplingOptions(SkFilterMode::kLinear));
          return;
        }
      }
    }
  }
  paint.setImageFilter(SkImageFilters::Blur(radius, radius, nullptr));
  canvas.drawRect(rect, paint);
}

class FluidLayer : public CALayer {
  struct Pose {
    NXPoint position, radius;
    NXFloat opacity = 1;
  };
  struct Blob {
    UIColor color;
    Pose from, to;
    double changed = 0, next = 0;
    bool highlight = false;
  };
  std::vector<Blob> blobs;
  NXFloat speed, blur;
  std::mt19937 random{std::random_device{}()};
  using Clock = std::chrono::steady_clock;
  Clock::time_point start = Clock::now();
  double elapsed() const {
    return std::chrono::duration<double>(Clock::now() - start).count();
  }
  NXFloat uniform(NXFloat a, NXFloat b) {
    return std::uniform_real_distribution<NXFloat>(a, b)(random);
  }
  Pose destination() {
    const auto ratio = bounds().height() > 0
                           ? std::max(bounds().width() / bounds().height(), 1.f)
                           : 1.f;
    const auto size = uniform(.15, .75);
    return {{uniform(0, 1), uniform(0, 1)},
            {size, size * ratio * uniform(.25, 1.75)},
            uniform(.5, 1)};
  }
  double spring(double elapsed) const {
    const double mass = 10 / std::max(.0001f, speed), stiffness = 100,
                 damping = 50;
    const auto alpha = damping / (2 * mass),
               omega = std::sqrt(stiffness / mass);
    if (alpha < omega) {
      const auto beta = std::sqrt(omega * omega - alpha * alpha);
      return 1 - std::exp(-alpha * elapsed) *
                     (std::cos(beta * elapsed) +
                      alpha / beta * std::sin(beta * elapsed));
    }
    if (std::abs(alpha - omega) < 1e-6)
      return 1 - std::exp(-alpha * elapsed) * (1 + alpha * elapsed);
    const auto beta = std::sqrt(alpha * alpha - omega * omega);
    return 1 - std::exp(-alpha * elapsed) *
                   (std::cosh(beta * elapsed) +
                    alpha / beta * std::sinh(beta * elapsed));
  }
  Pose pose(const Blob &blob, double time) const {
    auto p =
        speed > 0 ? NXFloat(spring(std::max(0., time - blob.changed))) : 0.f;
    return {blob.from.position + (blob.to.position - blob.from.position) * p,
            blob.from.radius + (blob.to.radius - blob.from.radius) * p,
            blob.from.opacity + (blob.to.opacity - blob.from.opacity) * p};
  }

public:
  FluidLayer(std::vector<UIColor> base, std::vector<UIColor> highlights,
             NXFloat speed, NXFloat blur)
      : speed(speed), blur(blur) {
    for (auto color : base)
      blobs.push_back({color, {}, {}, 0, 0, false});
    for (auto color : highlights)
      blobs.push_back({color, {}, {}, 0, 0, true});
    for (auto &blob : blobs) {
      blob.from = blob.to = destination();
      blob.from.opacity = blob.to.opacity = 1;
      blob.next = speed > 0 ? uniform(.8 / speed, 1.2 / speed) : 1e100;
    }
  }
  FluidLayer(FluidLayer *other)
      : CALayer(other), blobs(other->blobs), speed(other->speed),
        blur(other->blur), random(other->random), start(other->start) {}
  std::shared_ptr<CALayer> copy() override {
    return new_shared<FluidLayer>(this);
  }
  void tick() {
    const auto time = elapsed();
    if (bounds().width() <= 0 || bounds().height() <= 0)
      return;
    for (auto &blob : blobs)
      if (time >= blob.next) {
        blob.from = pose(blob, time);
        blob.to = destination();
        blob.changed = time;
        blob.next = time + uniform(.8 / speed, 1.2 / speed);
      }
    setNeedsDisplay();
  }
  void draw(SkCanvas *canvas) override {
    const auto time = elapsed();
    const auto size = bounds().size;
    if (size.width <= 0 || size.height <= 0)
      return;
    sk_sp<SkShader> base, highlights;
    for (const auto &blob : blobs) {
      const auto state = pose(blob, time);
      auto color = SkColor4f::FromColor(blob.color.raw());
      color.fA *= std::clamp(state.opacity, 0.f, 1.f);
      const SkColor4f colors[] = {color, color, {color.fR, color.fG, color.fB, 0}};
      const float positions[] = {0, .9, 1};
      const SkGradient gradient(
          SkGradient::Colors({colors, 3}, {positions, 3}, SkTileMode::kClamp), {});
      SkMatrix matrix;
      matrix.setScaleTranslate(
          std::max(.001f, state.radius.x * size.width),
          std::max(.001f, state.radius.y * size.height),
          state.position.x * size.width, state.position.y * size.height);
      auto shader = SkShaders::RadialGradient({0, 0}, 1, gradient, &matrix);
      auto &group = blob.highlight ? highlights : base;
      group = group ? SkShaders::Blend(SkBlendMode::kSrcOver, std::move(group),
                                       std::move(shader)) : std::move(shader);
    }
    if (!base && !highlights)
      return;

    // Both groups share the same blur. Blend them in the paint so drawing the
    // animated background needs only the filter's offscreen layer.
    if (base && highlights)
      base = SkShaders::Blend(SkBlendMode::kOverlay, std::move(base),
                              std::move(highlights));
    SkPaint paint;
    paint.setShader(base ? std::move(base) : std::move(highlights));
    const auto radius = std::pow(std::min(size.width, size.height), blur);
    drawBlurredGradient(*canvas, SkRect::MakeWH(size.width, size.height),
                        std::move(paint), radius);
  }
};
class FluidView : public UIView {
  std::unique_ptr<CADisplayLink> link;

public:
  FluidView(std::vector<UIColor> base, std::vector<UIColor> highlights,
            NXFloat speed, NXFloat blur)
      : UIView({}, new_shared<FluidLayer>(std::move(base),
                                          std::move(highlights), speed, blur)) {
    setClipsToBounds(true);
    setBackgroundColor(UIColor::systemBackground);
    if (speed <= 0) return;
    link =
        std::make_unique<CADisplayLink>([weak = weak_from_base<FluidView>()] {
          const auto self = weak.lock();
          if (!self || !self->window()) return;
          for (std::shared_ptr<UIView> view = self; view; view = view->superview().lock())
            if (view->isHidden() || view->alpha() < .01f) return;
          std::static_pointer_cast<FluidLayer>(self->layer())->tick();
        });
  }
};
} // namespace
UIFluidGradientView::UIFluidGradientView(std::vector<UIColor> blobs,
                                         std::vector<UIColor> highlights,
                                         NXFloat speed, NXFloat blur) {
  setView(new_shared<FluidView>(std::move(blobs), std::move(highlights), speed,
                                blur));
}
} // namespace ReManga
