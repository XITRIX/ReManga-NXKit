#pragma once
#include "ErrorViewModel.h"
#include <UIKit.h>
namespace ReManga {
class ErrorViewController : public NXKit::UIViewController {
public:
  explicit ErrorViewController(std::shared_ptr<ErrorViewModel> model)
      : viewModel(std::move(model)) {}
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;

private:
  std::shared_ptr<ErrorViewModel> viewModel;
  std::shared_ptr<NXKit::UILabel> errorTitle, errorText;
  std::shared_ptr<NXKit::UIButton> retryButton;
  DisposeBag disposeBag;
};
} // namespace ReManga
