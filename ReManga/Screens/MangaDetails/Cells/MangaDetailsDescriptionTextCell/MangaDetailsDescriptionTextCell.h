#pragma once
#include "Classes/Impls/MvvmCollectionViewCell.h"
#include "MangaDetailsDescriptionTextViewModel.h"
namespace ReManga {
class MangaDetailsDescriptionTextCell
    : public MvvmCollectionViewCell<MangaDetailsDescriptionTextViewModel> {
public:
  MangaDetailsDescriptionTextCell();
  void
  setup(const std::shared_ptr<MangaDetailsDescriptionTextViewModel> &) override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<NXKit::UILabel> textLabel, fullTextMeasurement;
  std::shared_ptr<NXKit::UIButton> expandButton;
  bool expanded = false, showExpand = false;
  NXKit::NXSize measure(NXKit::NXSize);
};
} // namespace ReManga
