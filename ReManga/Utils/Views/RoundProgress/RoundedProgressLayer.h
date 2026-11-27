#pragma once
#include <CAShapeLayer.h>
namespace ReManga {
class RoundedProgressLayer : public NXKit::CAShapeLayer {
public:
  RoundedProgressLayer() = default;
  explicit RoundedProgressLayer(RoundedProgressLayer *layer)
      : CAShapeLayer(layer) {}
  std::shared_ptr<NXKit::CALayer> copy() override {
    return NXKit::new_shared<RoundedProgressLayer>(this);
  }
  NXKit::NXFloat progress() const { return strokeEnd(); }
  void setProgress(NXKit::NXFloat value) { setStrokeEnd(value); }
  NXKit::NXFloat strokeWidth() const { return lineWidth(); }
  void setStrokeWidth(NXKit::NXFloat value) { setLineWidth(value); }
  NXKit::UIColor color() const {
    return strokeColor().value_or(NXKit::UIColor::clear);
  }
  void setColor(NXKit::UIColor value) { setStrokeColor(value); }
};
} // namespace ReManga
