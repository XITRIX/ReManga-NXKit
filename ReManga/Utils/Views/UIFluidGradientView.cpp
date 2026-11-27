// FluidGradient motion/composition port; see Libraries/FluidGradient/LICENSE.
#include "UIFluidGradientView.h"
#include "include/effects/SkGradient.h"
#include "include/effects/SkImageFilters.h"
#include <CADisplayLink.h>
#include <Timer.h>
#include <cmath>
#include <random>
using namespace NXKit;
namespace ReManga {
namespace {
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
  Timer clock;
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
        blur(other->blur), random(other->random), clock(other->clock) {}
  std::shared_ptr<CALayer> copy() override {
    return new_shared<FluidLayer>(this);
  }
  void tick() {
    const auto time = (Timer() - clock) / 1000.;
    if (speed <= 0)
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
    const auto time = (Timer() - clock) / 1000.;
    const auto size = bounds().size;
    if (size.width <= 0 || size.height <= 0)
      return;
    SkPaint blurred;
    const auto radius = std::pow(std::min(size.width, size.height), blur);
    blurred.setImageFilter(SkImageFilters::Blur(radius, radius, nullptr));
    SkRect rect = SkRect::MakeWH(size.width, size.height);
    canvas->saveLayer(&rect, &blurred);
    for (bool highlights : {false, true}) {
      SkPaint blend;
      if (highlights)
        blend.setBlendMode(SkBlendMode::kOverlay);
      canvas->saveLayer(&rect, &blend);
      for (const auto &blob : blobs)
        if (blob.highlight == highlights) {
          auto state = pose(blob, time);
          const auto c = SkColor4f::FromColor(blob.color.raw());
          SkColor4f colors[] = {c, c, {c.fR, c.fG, c.fB, 0}};
          float positions[] = {0, .9, 1};
          SkGradient gradient(SkGradient::Colors({colors, 3}, {positions, 3},
                                                 SkTileMode::kClamp),
                              {});
          SkMatrix matrix;
          matrix.setScaleTranslate(
              std::max(.001f, state.radius.x * size.width),
              std::max(.001f, state.radius.y * size.height),
              state.position.x * size.width, state.position.y * size.height);
          SkPaint paint;
          paint.setAlphaf(std::clamp(state.opacity, 0.f, 1.f));
          paint.setShader(
              SkShaders::RadialGradient({0, 0}, 1, gradient, &matrix));
          canvas->drawRect(rect, paint);
        }
      canvas->restore();
    }
    canvas->restore();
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
    link =
        std::make_unique<CADisplayLink>([weak = weak_from_base<FluidView>()] {
          if (auto self = weak.lock(); self && self->window())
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
