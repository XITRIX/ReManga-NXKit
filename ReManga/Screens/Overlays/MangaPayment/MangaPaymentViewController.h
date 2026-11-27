#pragma once
#include "Base/BaseViewController.h"
#include "MangaPaymentViewModel.h"
namespace ReManga {
class MangaPaymentViewController
    : public BaseViewController<MangaPaymentViewModel> {
public:
  explicit MangaPaymentViewController(std::shared_ptr<MangaPaymentViewModel> vm)
      : BaseViewController(std::move(vm)) {}
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;

private:
  std::shared_ptr<NXKit::UILabel> titleLabel, costLabel;
  std::shared_ptr<NXKit::UIButton> payButton;
};
} // namespace ReManga
