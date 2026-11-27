#pragma once
#include "Classes/Impls/MvvmCollectionViewCell.h"
#include "MangaReaderPageViewModel.h"
namespace ReManga {
class MangaReaderPageCell
    : public MvvmCollectionViewCell<MangaReaderPageViewModel> {
public:
  MangaReaderPageCell();
  void setup(const std::shared_ptr<MangaReaderPageViewModel> &) override;
  void prepareForReuse() override;
  void layoutSubviews() override;
  bool hasDecodedImage() const { return bool(imageView->image()); }

private:
  std::shared_ptr<NXKit::UIImageView> imageView;
  std::shared_ptr<NXKit::UIActivityIndicatorView> activityView;
  size_t generation = 0;
};
} // namespace ReManga
