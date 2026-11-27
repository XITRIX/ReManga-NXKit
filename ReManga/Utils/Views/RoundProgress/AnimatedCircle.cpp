#include "AnimatedCircle.h"
using namespace NXKit;
namespace ReManga {
AnimatedCircle::AnimatedCircle()
    : UIView({}, new_shared<RoundedProgressLayer>()) {
  progressLayer()->setFillColor(UIColor::clear);
  progressLayer()->setLineCap(CAShapeLayerLineCap::round);
  progressLayer()->setStrokeStart(0);
  progressLayer()->setProgress(0);
  progressLayer()->setStrokeWidth(3);
  progressLayer()->setColor(tintColor());
}
void AnimatedCircle::tintColorDidChange() {
  UIView::tintColorDidChange();
  progressLayer()->setColor(tintColor());
}
void AnimatedCircle::layoutSubviews() {
  UIView::layoutSubviews();
  const auto inset =
      std::max(0.f, std::min({strokeWidth() / 2, bounds().width() / 2,
                              bounds().height() / 2}));
  auto path = UIBezierPath::bezierPathWithOvalInRect(
      NXRect{bounds().minX() + inset, bounds().minY() + inset,
             bounds().width() - 2 * inset, bounds().height() - 2 * inset});
  path->applyTransform(NXAffineTransform::rotationBy(-90));
  path->applyTransform(NXAffineTransform::translationBy(0, bounds().height()));
  progressLayer()->setPath(path->cgPath());
}
} // namespace ReManga
