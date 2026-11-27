#include "ProfileUserAccountCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
ProfileUserAccountViewModel::makeCell() const {
  return new_shared<ProfileUserAccountCell>(services);
}
void ProfileUserAccountViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<ProfileUserAccountCell>(cell)->setup(
      std::static_pointer_cast<ProfileUserAccountViewModel>(
          shared_from_this()));
}
ProfileUserAccountCell::ProfileUserAccountCell(
    std::shared_ptr<Services> services)
    : services(std::move(services)) {
  setAccessories({UICellAccessory::disclosureIndicator()});
  imageView = new_shared<UIImageView>();
  imageView->setContentMode(UIViewContentMode::scaleAspectFit);
  imageView->layer()->setCornerRadius(16);
  imageView->setClipsToBounds(true);
  titleLabel = new_shared<UILabel>();
  titleLabel->setFont(UIFont::systemFontOfSize(15, UIFontWeightSemibold));
  currencyLabel = new_shared<UILabel>();
  currencyLabel->setFont(UIFont::systemFontOfSize(13));
  currencyLabel->setTextColor(UIColor::systemGreen);
  for (auto child : std::vector<std::shared_ptr<UIView>>{imageView, titleLabel,
                                                         currencyLabel})
    contentView()->addSubview(child);
}
void ProfileUserAccountCell::setup(
    const std::shared_ptr<ProfileUserAccountViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  auto weak = weak_from_base<ProfileUserAccountCell>();
  disposeBag.push_back(vm->title.bind([weak](const auto &value) {
    if (auto self = weak.lock())
      self->titleLabel->setText(value);
  }));
  disposeBag.push_back(vm->currency.bind([weak](const auto &value) {
    if (auto self = weak.lock()) {
      self->currencyLabel->setText(value.value_or(""));
      self->currencyLabel->setHidden(!value || value->empty());
      self->invalidateIntrinsicContentSize();
      self->setNeedsLayout();
    }
  }));
  disposeBag.push_back(vm->image.bind([weak](const auto &value) {
    if (auto self = weak.lock()) {
      const auto generation = ++self->imageGeneration;
      self->imageView->setImage(nullptr);
      self->imageView->setHidden(!value);
      if (value && !value->empty() && self->services)
        self->services->image(*value, [weak, generation](auto result) {
          if (auto self = weak.lock();
              self && self->imageGeneration == generation && result)
            self->imageView->setImage(result.value);
        });
      self->invalidateIntrinsicContentSize();
      self->setNeedsLayout();
    }
  }));
}
void ProfileUserAccountCell::prepareForReuse() {
  MvvmCollectionViewListCell::prepareForReuse();
  ++imageGeneration;
  imageView->setImage(nullptr);
}
NXSize ProfileUserAccountCell::sizeThatFits(NXSize size) {
  const auto height =
      titleLabel->sizeThatFits({size.width, 1000}).height +
      (currencyLabel->isHidden()
           ? 0
           : currencyLabel->sizeThatFits({size.width, 1000}).height);
  return {size.width, std::max(32.f, height) + 16};
}
void ProfileUserAccountCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  imageView->setFrame({m.left, (b.height() - 32) / 2, 32, 32});
  const auto x = m.left + (imageView->isHidden() ? 0.f : 48.f);
  const auto width = std::max(0.f, b.width() - m.right - x);
  const auto a = titleLabel->sizeThatFits({width, 1000}).height,
             c = currencyLabel->isHidden()
                     ? 0
                     : currencyLabel->sizeThatFits({width, 1000}).height;
  titleLabel->setFrame({x, (b.height() - a - c) / 2, width, a});
  currencyLabel->setFrame({x, (b.height() - a - c) / 2 + a, width, c});
}
} // namespace ReManga
