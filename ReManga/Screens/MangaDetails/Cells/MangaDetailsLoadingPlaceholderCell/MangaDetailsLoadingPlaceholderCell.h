#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "MangaDetailsLoadingPlaceholderViewModel.h"
namespace ReManga {
class MangaDetailsLoadingPlaceholderCell
    : public MvvmCollectionViewListCell<
          MangaDetailsLoadingPlaceholderViewModel> {
public:
  MangaDetailsLoadingPlaceholderCell();
  void setup(const std::shared_ptr<MangaDetailsLoadingPlaceholderViewModel> &)
      override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<NXKit::UIActivityIndicatorView> activityView;
  bool compact = false;
};
} // namespace ReManga
