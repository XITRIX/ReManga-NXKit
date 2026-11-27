#pragma once
#include <UIKit.h>
#include <CADisplayLink.h>
#include <UISheetPresentationController.h>
#include <cmath>
#include <limits>

namespace ReManga {
// Lifetime equivalent of the source's contentSize Combine subscription. NXKit
// has no portable KVO publisher; observe settled layout on the main display link.
class BottomSheetBinding {
public:
  std::shared_ptr<NXKit::CADisplayLink> displayLink;
  NXKit::NXFloat lastHeight = std::numeric_limits<NXKit::NXFloat>::quiet_NaN();
};

inline std::shared_ptr<BottomSheetBinding> applyBottomSheetDetents(
    const std::shared_ptr<NXKit::UIViewController> &controller,
    const std::shared_ptr<NXKit::UIScrollView> &scrollView = nullptr,
    std::function<NXKit::NXFloat()> extra = [] { return 0.f; }) {
  using namespace NXKit;
  auto owner = std::dynamic_pointer_cast<UIViewController>(
      controller->navigationController());
  if (!owner)
    owner = controller;
  const auto sheet = owner->sheetPresentationController();
  if (!sheet)
    return nullptr;
  sheet->setPrefersGrabberVisible(true);
  controller->view()->setBackgroundColor(std::nullopt);
  if (!scrollView) {
    sheet->setDetents({UISheetPresentationController::Detent::medium(),
                       UISheetPresentationController::Detent::large()});
    return nullptr;
  }
  scrollView->setBackgroundColor(std::nullopt);
  auto height = [weakController = std::weak_ptr<UIViewController>(controller),
                 weakScroll = std::weak_ptr<UIScrollView>(scrollView), extra] {
    auto controller = weakController.lock();
    auto scroll = weakScroll.lock();
    return controller && scroll
               ? scroll->contentSize().height +
                     controller->view()->layoutMargins().top + extra()
               : 0.f;
  };
  sheet->setDetents({UISheetPresentationController::Detent::custom(
      [height](const auto &context) {
        return std::min(height(), context.maximumDetentValue);
      })});
  auto binding = std::make_shared<BottomSheetBinding>();
  binding->displayLink = std::make_shared<CADisplayLink>(
      [weakBinding = std::weak_ptr<BottomSheetBinding>(binding),
       weakSheet = std::weak_ptr<UISheetPresentationController>(sheet), height] {
        auto binding = weakBinding.lock();
        auto sheet = weakSheet.lock();
        if (!binding || !sheet)
          return;
        const auto current = height();
        if (std::isfinite(binding->lastHeight) &&
            std::abs(current - binding->lastHeight) < .01f)
          return;
        binding->lastHeight = current;
        sheet->animateChanges([sheet] { sheet->invalidateDetents(); });
      });
  return binding;
}
} // namespace ReManga
