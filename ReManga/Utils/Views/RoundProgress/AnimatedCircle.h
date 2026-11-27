#pragma once
#include "RoundedProgressLayer.h"
#include <UIView.h>
namespace ReManga {
class AnimatedCircle : public NXKit::UIView {
public:
  AnimatedCircle();
  void setProgress(NXKit::NXFloat value) {
    progressLayer()->setProgress(value);
  }
  NXKit::NXFloat progress() const { return progressLayer()->progress(); }
  void setStrokeWidth(NXKit::NXFloat value) {
    progressLayer()->setStrokeWidth(value);
    setNeedsLayout();
  }
  NXKit::NXFloat strokeWidth() const { return progressLayer()->strokeWidth(); }
  void tintColorDidChange() override;
  void layoutSubviews() override;

private:
  std::shared_ptr<RoundedProgressLayer> progressLayer() const {
    return std::static_pointer_cast<RoundedProgressLayer>(layer());
  }
};
} // namespace ReManga
