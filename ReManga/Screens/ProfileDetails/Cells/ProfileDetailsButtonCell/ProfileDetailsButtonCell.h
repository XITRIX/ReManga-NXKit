#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "ProfileDetailsButtonViewModel.h"
#include <UIImageView.h>
#include <UILabel.h>

namespace ReManga {
class ProfileDetailsButtonCell : public MvvmCollectionViewListCell<ProfileDetailsButtonViewModel> {
public:
  ProfileDetailsButtonCell();
  void setup(const std::shared_ptr<ProfileDetailsButtonViewModel> &) override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;
  void layoutSubviews() override;

private:
  std::shared_ptr<NXKit::UIImageView> imageView;
  std::shared_ptr<NXKit::UILabel> label;
};
} // namespace ReManga
