#pragma once
#include <UIKit.h>
namespace ReManga {
class GradientView : public NXKit::UIView {
public:
  GradientView() : UIView({}, NXKit::new_shared<NXKit::CAGradientLayer>()) {
    updateColors();
  }
  NXKit::UIColor startColor = NXKit::UIColor::white,
                 endColor = NXKit::UIColor::black;
  void updateColors() {
    std::static_pointer_cast<NXKit::CAGradientLayer>(layer())->setColors(
        {startColor, endColor});
  }
  void traitCollectionDidChange(
      std::shared_ptr<NXKit::UITraitCollection> previous) override {
    UIView::traitCollectionDidChange(previous);
    updateColors();
  }
};
} // namespace ReManga
