#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "ProfileColorPickerViewModel.h"
namespace ReManga {
class ProfileColorPickerCell
    : public MvvmCollectionViewListCell<ProfileColorPickerViewModel> {
public:
  ProfileColorPickerCell();
  void setup(const std::shared_ptr<ProfileColorPickerViewModel> &) override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  class Delegates;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<NXKit::UIScrollView> scrollView;
  std::shared_ptr<NXKit::UIView> colorsStack;
  std::vector<std::shared_ptr<NXKit::UIControl>> colorViews;
  void colorPicker();
};
} // namespace ReManga
