#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "ProfileAccountViewModel.h"
namespace ReManga {
class ProfileAccountCell
    : public MvvmCollectionViewListCell<ProfileAccountViewModel> {
public:
  ProfileAccountCell();
  void setup(const std::shared_ptr<ProfileAccountViewModel> &) override;
  void layoutSubviews() override;
  void traitCollectionDidChange(
      std::shared_ptr<NXKit::UITraitCollection>) override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<NXKit::UIImageView> image;
  std::shared_ptr<NXKit::UILabel> title, subtitle;
};
} // namespace ReManga
