#pragma once
#include "AnimatedCircle.h"
namespace ReManga {
class RoundedProgress : public NXKit::UIView {
public:
  RoundedProgress();
  NXKit::NXFloat progress() const { return foregroundCircleView->progress(); }
  void setProgress(NXKit::NXFloat value) {
    foregroundCircleView->setProgress(value);
  }
  NXKit::NXFloat strokeWidth() const {
    return foregroundCircleView->strokeWidth();
  }
  void setStrokeWidth(NXKit::NXFloat value) {
    backgroundCircleView->setStrokeWidth(value);
    foregroundCircleView->setStrokeWidth(value);
  }
  NXKit::UIColor trackTint() const { return backgroundCircleView->tintColor(); }
  void setTrackTint(NXKit::UIColor value) {
    backgroundCircleView->setTintColor(value);
  }
  void layoutSubviews() override;

private:
  std::shared_ptr<AnimatedCircle> backgroundCircleView, foregroundCircleView;
};
} // namespace ReManga
