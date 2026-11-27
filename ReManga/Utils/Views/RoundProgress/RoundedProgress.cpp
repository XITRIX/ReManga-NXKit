#include "RoundedProgress.h"
using namespace NXKit;
namespace ReManga {
RoundedProgress::RoundedProgress()
    : backgroundCircleView(new_shared<AnimatedCircle>()),
      foregroundCircleView(new_shared<AnimatedCircle>()) {
  backgroundCircleView->setProgress(1);
  backgroundCircleView->setTintColor(UIColor::gray);
  addSubview(backgroundCircleView);
  addSubview(foregroundCircleView);
  setStrokeWidth(3);
}
void RoundedProgress::layoutSubviews() {
  UIView::layoutSubviews();
  backgroundCircleView->setFrame(bounds());
  foregroundCircleView->setFrame(bounds());
}
} // namespace ReManga
