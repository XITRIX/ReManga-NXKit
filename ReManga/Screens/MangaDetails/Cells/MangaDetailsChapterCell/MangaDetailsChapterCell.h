#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "MangaDetailsChapterViewModel.h"
#include "Utils/Views/RoundProgress/RoundedProgress.h"
namespace ReManga {
class MangaDetailsChapterCell
    : public MvvmCollectionViewListCell<MangaDetailsChapterViewModel> {
public:
  MangaDetailsChapterCell();
  void setup(const std::shared_ptr<MangaDetailsChapterViewModel> &) override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<NXKit::UILabel> tomeLabel, nameLabel, dateLabel, teamLabel;
  std::shared_ptr<NXKit::UIImageView> lockImageView, heartImageView,
      downloadedImageView;
  std::shared_ptr<RoundedProgress> downloadProgressView;
  NXKit::NXFloat titleRowHeight();
  void updateEditingAccessories();
};
} // namespace ReManga
