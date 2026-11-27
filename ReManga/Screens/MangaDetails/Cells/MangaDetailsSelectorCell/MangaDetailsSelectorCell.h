#pragma once
#include "Classes/Impls/MvvmCollectionViewCell.h"
#include "MangaDetailsSelectorViewModel.h"
namespace ReManga {
class MangaDetailsSelectorCell
    : public MvvmCollectionViewCell<MangaDetailsSelectorViewModel> {
public:
  MangaDetailsSelectorCell();
  void setup(const std::shared_ptr<MangaDetailsSelectorViewModel> &) override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<NXKit::UISegmentedControl> segmentControl;
};
} // namespace ReManga
