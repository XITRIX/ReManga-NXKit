#pragma once
#include "Classes/Impls/MvvmCollectionViewCell.h"
#include "DetailsHeaderCapViewModel.h"
namespace ReManga {
class DetailsHeaderCap
    : public MvvmCollectionViewCell<DetailsHeaderCapViewModel> {
public:
  DetailsHeaderCap();
  void setup(const std::shared_ptr<DetailsHeaderCapViewModel> &) override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<NXKit::UIView> cardView;
  std::array<std::shared_ptr<NXKit::UILabel>, 4> labels;
  std::array<std::shared_ptr<NXKit::UIImageView>, 4> icons;
};
} // namespace ReManga
