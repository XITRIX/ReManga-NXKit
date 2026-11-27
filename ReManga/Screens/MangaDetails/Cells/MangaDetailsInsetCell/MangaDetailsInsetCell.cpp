#include "MangaDetailsInsetCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsInsetViewModel::makeCell() const {
  return new_shared<MangaDetailsInsetCell>();
}
void MangaDetailsInsetViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<MangaDetailsInsetCell>(cell)->setup(
      std::static_pointer_cast<MangaDetailsInsetViewModel>(shared_from_this()));
}
MangaDetailsInsetCell::MangaDetailsInsetCell() {
  setUserInteractionEnabled(false);
}
void MangaDetailsInsetCell::setup(
    const std::shared_ptr<MangaDetailsInsetViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  disposeBag.push_back(vm->height.bind(
      [weak = weak_from_base<MangaDetailsInsetCell>()](NXFloat height) {
        if (auto self = weak.lock()) {
          self->preferredHeight = height;
          self->invalidateIntrinsicContentSize();
        }
      }));
}
NXSize MangaDetailsInsetCell::sizeThatFits(NXSize size) {
  return {size.width, preferredHeight.value_or(0)};
}
UICollectionViewLayoutAttributes
MangaDetailsInsetCell::preferredLayoutAttributesFitting(
    UICollectionViewLayoutAttributes attributes) {
  attributes.frame.size.height = preferredHeight.value_or(0);
  return attributes;
}
void MangaDetailsInsetCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
}
} // namespace ReManga
