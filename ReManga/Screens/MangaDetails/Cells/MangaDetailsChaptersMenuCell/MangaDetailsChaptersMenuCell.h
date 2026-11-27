#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "MangaDetailsChaptersMenuViewModel.h"
namespace ReManga {
class MangaDetailsChaptersMenuCell
    : public MvvmCollectionViewListCell<MangaDetailsChaptersMenuViewModel> {
public:
  MangaDetailsChaptersMenuCell();
  void
  setup(const std::shared_ptr<MangaDetailsChaptersMenuViewModel> &) override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<NXKit::UIButton> downloadButton, downloadCancelButton,
      selectAllButton, revertChaptersButton, unrevertChaptersButton;
  bool download = false;
};
} // namespace ReManga
