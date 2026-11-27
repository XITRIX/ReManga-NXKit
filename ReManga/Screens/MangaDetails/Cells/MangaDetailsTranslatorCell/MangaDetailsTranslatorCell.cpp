#include "MangaDetailsTranslatorCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsTranslatorViewModel::makeCell() const {
  return new_shared<MangaDetailsTranslatorCell>();
}
void MangaDetailsTranslatorViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &c) {
  std::dynamic_pointer_cast<MangaDetailsTranslatorCell>(c)->setup(
      std::static_pointer_cast<MangaDetailsTranslatorViewModel>(
          shared_from_this()));
}
MangaDetailsTranslatorCell::MangaDetailsTranslatorCell() {
  imageView = new_shared<UIImageView>();
  imageView->setContentMode(UIViewContentMode::scaleAspectFill);
  imageView->setClipsToBounds(true);
  imageView->setBackgroundColor(UIColor::secondarySystemBackground);
  imageView->layer()->setCornerRadius(16);
  imageView->layer()->setCornerCurve(CALayerCornerCurve::continuous);
  titleLabel = new_shared<UILabel>();
  titleLabel->setFont(UIFont::boldSystemFontOfSize(21));
  subtitleLabel = new_shared<UILabel>();
  subtitleLabel->setFont(UIFont::systemFontOfSize(15));
  subtitleLabel->setTextColor(UIColor::secondaryLabel);
  activityView = new_shared<UIActivityIndicatorView>();
  for (auto v : std::vector<std::shared_ptr<UIView>>{
           imageView, titleLabel, subtitleLabel, activityView})
    contentView()->addSubview(v);
}
void MangaDetailsTranslatorCell::setup(
    const std::shared_ptr<MangaDetailsTranslatorViewModel> &vm) {
  MvvmCollectionViewListCell::setup(vm);
  titleLabel->setText(vm->model.title);
  subtitleLabel->setText(vm->model.type);
  imageView->setImage(nullptr);
  const auto ticket = ++generation;
  activityView->setHidden(vm->model.imagePath.empty());
  if (!vm->model.imagePath.empty()) {
    activityView->startAnimating();
    vm->services->image(
        vm->model.imagePath,
        [weak = weak_from_base<MangaDetailsTranslatorCell>(), ticket](auto r) {
          if (auto self = weak.lock(); self && ticket == self->generation) {
            self->activityView->stopAnimating();
            if (r)
              self->imageView->setImage(r.value);
          }
        });
  }
}
void MangaDetailsTranslatorCell::prepareForReuse() {
  ++generation;
  MvvmCollectionViewListCell::prepareForReuse();
}
NXSize MangaDetailsTranslatorCell::sizeThatFits(NXSize size) {
  const auto m = contentView()->layoutMargins();
  const auto w = std::max(0.f, size.width - m.left - m.right - 68);
  return {
      size.width,
      16 + std::max(52.f, titleLabel->sizeThatFits({w, 10000}).height +
                              subtitleLabel->sizeThatFits({w, 10000}).height)};
}
void MangaDetailsTranslatorCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  const auto w = std::max(0.f, b.width() - m.left - m.right - 68);
  imageView->setFrame({m.left, (b.height() - 52) / 2, 52, 52});
  activityView->setFrame({m.left + 16, (b.height() - 20) / 2, 20, 20});
  const auto th = titleLabel->sizeThatFits({w, 10000}).height,
             sh = subtitleLabel->sizeThatFits({w, 10000}).height;
  titleLabel->setFrame({m.left + 68, (b.height() - th - sh) / 2, w, th});
  subtitleLabel->setFrame({m.left + 68, (b.height() + th - sh) / 2, w, sh});
}
} // namespace ReManga
