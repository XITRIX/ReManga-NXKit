#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "MangaDetailsHeaderViewModel.h"
namespace ReManga {
class MangaDetailsHeaderCell
    : public MvvmCollectionViewListCell<MangaDetailsHeaderViewModel> {
public:
  MangaDetailsHeaderCell();
  void setup(const std::shared_ptr<MangaDetailsHeaderViewModel> &) override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<NXKit::UILabel> titleLabel;
};
} // namespace ReManga
