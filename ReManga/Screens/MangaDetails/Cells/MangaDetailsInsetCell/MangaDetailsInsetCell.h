#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "MangaDetailsInsetViewModel.h"
namespace ReManga {
class MangaDetailsInsetCell
    : public MvvmCollectionViewListCell<MangaDetailsInsetViewModel> {
public:
  MangaDetailsInsetCell();
  void setup(const std::shared_ptr<MangaDetailsInsetViewModel> &) override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;
  NXKit::UICollectionViewLayoutAttributes preferredLayoutAttributesFitting(
      NXKit::UICollectionViewLayoutAttributes) override;

private:
  std::optional<NXKit::NXFloat> preferredHeight;
};
} // namespace ReManga
