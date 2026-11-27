#include "ProfileAccountCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
ProfileAccountViewModel::makeCell() const {
  return new_shared<ProfileAccountCell>();
}
void ProfileAccountViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<ProfileAccountCell>(cell)->setup(
      std::static_pointer_cast<ProfileAccountViewModel>(shared_from_this()));
}
ProfileAccountCell::ProfileAccountCell() {
  image = new_shared<UIImageView>();
  image->setContentMode(UIViewContentMode::scaleAspectFit);
  title = new_shared<UILabel>();
  title->setFont(UIFont::systemFontOfSize(17, UIFontWeightSemibold));
  subtitle = new_shared<UILabel>();
  subtitle->setFont(UIFont::systemFontOfSize(13));
  subtitle->setTextColor(UIColor::secondaryLabel);
  for (auto child :
       std::vector<std::shared_ptr<UIView>>{image, title, subtitle})
    contentView()->addSubview(child);
}
void ProfileAccountCell::setup(
    const std::shared_ptr<ProfileAccountViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  auto weak = weak_from_base<ProfileAccountCell>();
  disposeBag.push_back(vm->title.bind([weak](const auto &value) {
    if (auto self = weak.lock())
      self->title->setText(value);
  }));
  disposeBag.push_back(vm->subtitle.bind([weak](const auto &value) {
    if (auto self = weak.lock()) {
      self->subtitle->setText(value.value_or(""));
      self->subtitle->setHidden(!value || value->empty());
      self->invalidateIntrinsicContentSize();
      self->setNeedsLayout();
    }
  }));
  disposeBag.push_back(vm->image.bind([weak](const auto &value) {
    if (auto self = weak.lock()) {
      if (value)
        value->setImage(self->image);
      else
        self->image->setImage(nullptr);
    }
  }));
}
void ProfileAccountCell::traitCollectionDidChange(
    std::shared_ptr<UITraitCollection> previous) {
  MvvmCollectionViewListCell::traitCollectionDidChange(previous);
  if (viewModel && viewModel->image.value())
    viewModel->image.value()->setImage(image);
}
NXSize ProfileAccountCell::sizeThatFits(NXSize size) {
  const auto text =
      title->sizeThatFits({size.width, 1000}).height +
      (subtitle->isHidden()
           ? 0
           : 4 + subtitle->sizeThatFits({size.width, 1000}).height);
  return {size.width, std::max(38.f, text) + 24};
}
void ProfileAccountCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  image->setFrame({m.left, (b.height() - 38) / 2, 38, 38});
  const auto x = m.left + 54;
  const auto width = std::max(0.f, b.width() - x - m.right);
  const auto a = title->sizeThatFits({width, 1000}).height;
  const auto c =
      subtitle->isHidden() ? 0.f : subtitle->sizeThatFits({width, 1000}).height;
  const auto total = a + (c ? 4 + c : 0);
  title->setFrame({x, (b.height() - total) / 2, width, a});
  subtitle->setFrame({x, (b.height() - total) / 2 + a + 4, width, c});
}
} // namespace ReManga
