#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "ProfileUserAccountViewModel.h"
namespace ReManga {
class ProfileUserAccountCell
    : public MvvmCollectionViewListCell<ProfileUserAccountViewModel> {
public:
  explicit ProfileUserAccountCell(std::shared_ptr<Services> services = {});
  void setup(const std::shared_ptr<ProfileUserAccountViewModel> &) override;
  void layoutSubviews() override;
  void prepareForReuse() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<Services> services;
  size_t imageGeneration = 0;
  std::shared_ptr<NXKit::UIImageView> imageView;
  std::shared_ptr<NXKit::UILabel> titleLabel, currencyLabel;
};
} // namespace ReManga
