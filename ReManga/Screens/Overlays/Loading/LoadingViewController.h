#pragma once
#include <UIKit.h>
namespace ReManga {
class LoadingViewController : public NXKit::UIViewController {
public:
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;

private:
  std::shared_ptr<NXKit::UIActivityIndicatorView> activityIndicator;
};
} // namespace ReManga
