#include "LoadingViewController.h"
using namespace NXKit;
namespace ReManga {
void LoadingViewController::viewDidLoad() {
  UIViewController::viewDidLoad();
  view()->setBackgroundColor(UIColor::systemBackground);
  activityIndicator =
      new_shared<UIActivityIndicatorView>(UIActivityIndicatorViewStyle::large);
  view()->addSubview(activityIndicator);
  activityIndicator->startAnimating();
}
void LoadingViewController::viewDidLayoutSubviews() {
  UIViewController::viewDidLayoutSubviews();
  const auto size = activityIndicator->sizeThatFits({});
  const auto bounds = view()->bounds();
  activityIndicator->setFrame({(bounds.width() - size.width) / 2,
                               (bounds.height() - size.height) / 2, size.width,
                               size.height});
}
} // namespace ReManga
