#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "MangaDetailsTranslatorViewModel.h"
namespace ReManga {
class MangaDetailsTranslatorCell
    : public MvvmCollectionViewListCell<MangaDetailsTranslatorViewModel> {
public:
  MangaDetailsTranslatorCell();
  void setup(const std::shared_ptr<MangaDetailsTranslatorViewModel> &) override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;
  void layoutSubviews() override;
  void prepareForReuse() override;

private:
  std::shared_ptr<NXKit::UIImageView> imageView;
  std::shared_ptr<NXKit::UILabel> titleLabel, subtitleLabel;
  std::shared_ptr<NXKit::UIActivityIndicatorView> activityView;
  size_t generation = 0;
};
} // namespace ReManga
