#include "MangaDetailsLoadingPlaceholderCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsLoadingPlaceholderViewModel::makeCell() const {
  return new_shared<MangaDetailsLoadingPlaceholderCell>();
}
void MangaDetailsLoadingPlaceholderViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<MangaDetailsLoadingPlaceholderCell>(cell)->setup(
      std::static_pointer_cast<MangaDetailsLoadingPlaceholderViewModel>(
          shared_from_this()));
}
MangaDetailsLoadingPlaceholderCell::MangaDetailsLoadingPlaceholderCell() {
  activityView =
      new_shared<UIActivityIndicatorView>(UIActivityIndicatorViewStyle::large);
  contentView()->addSubview(activityView);
}
void MangaDetailsLoadingPlaceholderCell::setup(
    const std::shared_ptr<MangaDetailsLoadingPlaceholderViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  auto weak = weak_from_base<MangaDetailsLoadingPlaceholderCell>();
  disposeBag.push_back(vm->isLoading.bind([weak](bool loading) {
    if (auto self = weak.lock()) {
      if (loading)
        self->activityView->startAnimating();
      else
        self->activityView->stopAnimating();
    }
  }));
  disposeBag.push_back(vm->isCompact.bind([weak](bool value) {
    if (auto self = weak.lock()) {
      self->compact = value;
      self->activityView->setStyle(value ? UIActivityIndicatorViewStyle::medium
                                         : UIActivityIndicatorViewStyle::large);
      self->invalidateIntrinsicContentSize();
    }
  }));
}
NXSize MangaDetailsLoadingPlaceholderCell::sizeThatFits(NXSize size) {
  return {size.width, 38.f + (compact ? 6.f : 96.f)};
}
void MangaDetailsLoadingPlaceholderCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto size = activityView->sizeThatFits({});
  activityView->setFrame({(b.width() - size.width) / 2,
                          (b.height() - size.height) / 2, size.width,
                          size.height});
}
} // namespace ReManga
