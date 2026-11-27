#pragma once
#include "MangaCellViewModel.h"
#include <UIKit.h>
namespace ReManga {
class MangaCell : public NXKit::UICollectionViewCell {
public:
  explicit MangaCell(std::shared_ptr<Services> services);
  void setup(const std::shared_ptr<MangaCellViewModel> &model);
  void prepareForReuse() override;
  void layoutSubviews() override;
  void traitCollectionDidChange(
      std::shared_ptr<NXKit::UITraitCollection> previous) override;

private:
  std::shared_ptr<Services> services;
  std::shared_ptr<NXKit::UILabel> titleLabel, bookmarkLabel;
  std::shared_ptr<NXKit::UIImageView> imageView;
  std::shared_ptr<NXKit::UIActivityIndicatorView> activityIndicator;
  std::shared_ptr<NXKit::UIView> bookmarkHolderView;
  std::optional<MangaCellViewModel::NewChapterType> type;
  DisposeBag disposeBag;
  size_t imageGeneration = 0;
  void applyBorderType();
};
} // namespace ReManga
