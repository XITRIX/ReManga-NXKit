#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "ProfileActiveBackendViewModel.h"
namespace ReManga {
class ProfileActiveBackendCell
    : public MvvmCollectionViewListCell<ProfileActiveBackendViewModel> {
public:
  ProfileActiveBackendCell();
  void setup(const std::shared_ptr<ProfileActiveBackendViewModel> &) override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<NXKit::UILabel> titleLabel, detailsLabel;
};
} // namespace ReManga
