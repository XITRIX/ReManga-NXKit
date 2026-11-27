#include "MangaDetailsHeaderCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsHeaderViewModel::makeCell() const {
  return new_shared<MangaDetailsHeaderCell>();
}
void MangaDetailsHeaderViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<MangaDetailsHeaderCell>(cell)->setup(
      std::static_pointer_cast<MangaDetailsHeaderViewModel>(
          shared_from_this()));
}
MangaDetailsHeaderCell::MangaDetailsHeaderCell() {
  titleLabel = new_shared<UILabel>();
  titleLabel->setFont(UIFont::systemFontOfSize(21, UIFontWeightBold));
  contentView()->addSubview(titleLabel);
}
void MangaDetailsHeaderCell::setup(
    const std::shared_ptr<MangaDetailsHeaderViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  disposeBag.push_back(vm->title.bind(
      [weak = weak_from_base<MangaDetailsHeaderCell>()](const auto &title) {
        if (auto self = weak.lock())
          self->titleLabel->setText(title);
      }));
}
NXSize MangaDetailsHeaderCell::sizeThatFits(NXSize size) {
  const auto m = contentView()->layoutMargins();
  return {size.width,
          24 + titleLabel
                   ->sizeThatFits(
                       {std::max(0.f, size.width - m.left - m.right), 1000})
                   .height};
}
void MangaDetailsHeaderCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  titleLabel->setFrame({m.left, 16, std::max(0.f, b.width() - m.left - m.right),
                        std::max(0.f, b.height() - 24)});
}
} // namespace ReManga
