#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "DownloadsMangaViewModel.h"
namespace ReManga {
class ListViewMangaCell
    : public MvvmCollectionViewListCell<ListViewMangaViewModelProtocol> {
public:
  explicit ListViewMangaCell(std::shared_ptr<Services>);
  void setup(const std::shared_ptr<ListViewMangaViewModelProtocol> &) override;
  void prepareForReuse() override;
  void layoutSubviews() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;

private:
  std::shared_ptr<Services> services;
  size_t imageGeneration = 0;
  std::shared_ptr<NXKit::UILabel> titleLabel, subtitleLabel;
  std::shared_ptr<NXKit::UIImageView> imageView, backendLogo;
  std::shared_ptr<NXKit::UIBlurView> backendLogoHolder;
  std::shared_ptr<NXKit::UIButton> continueReadingButton;
  std::shared_ptr<NXKit::UIActivityIndicatorView> continueReadingButtonLoader;
};
} // namespace ReManga
