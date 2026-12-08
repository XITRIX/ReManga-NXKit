#include "ProfileDetailsButtonCell.h"
#include <algorithm>
using namespace NXKit;

namespace ReManga {
std::shared_ptr<UICollectionViewCell> ProfileDetailsButtonViewModel::makeCell() const {
  return new_shared<ProfileDetailsButtonCell>();
}
void ProfileDetailsButtonViewModel::setupCell(const std::shared_ptr<UICollectionViewCell> &cell) {
  std::static_pointer_cast<ProfileDetailsButtonCell>(cell)->setup(
      std::static_pointer_cast<ProfileDetailsButtonViewModel>(shared_from_this()));
}
ProfileDetailsButtonCell::ProfileDetailsButtonCell() {
  imageView = new_shared<UIImageView>();
  imageView->setContentMode(UIViewContentMode::scaleAspectFit);
  label = new_shared<UILabel>();
  label->setFont(UIFont::systemFontOfSize(17));
  label->setNumberOfLines(0);
  contentView()->addSubview(imageView);
  contentView()->addSubview(label);
}
void ProfileDetailsButtonCell::setup(const std::shared_ptr<ProfileDetailsButtonViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  auto color = UIColor::label;
  if (vm->style == ProfileDetailsButtonViewModel::Style::tinted)
    color = UIColor::tint;
  else if (vm->style == ProfileDetailsButtonViewModel::Style::destructive)
    color = UIColor::systemRed;
  setTintColor(color);
  label->setTextColor(color);
  imageView->setImage(vm->image);
  imageView->setHidden(!vm->image);
  setAccessories(vm->disclosure ? std::vector{UICellAccessory::disclosureIndicator()}
                               : std::vector<UICellAccessory>{});
  disposeBag.push_back(vm->title.bind([weak = weak_from_base<ProfileDetailsButtonCell>()](const auto &value) {
    if (auto cell = weak.lock())
      cell->label->setText(value);
  }));
  setNeedsLayout();
}
NXSize ProfileDetailsButtonCell::sizeThatFits(NXSize size) {
  const auto margins = contentView()->layoutMargins();
  const auto leading = margins.left + (imageView->isHidden() ? 0.f : 40.f);
  const auto text = label->sizeThatFits({std::max(0.f, size.width - leading - margins.right), 10000});
  return {size.width, std::max(36.f, text.height) + 8};
}
void ProfileDetailsButtonCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto bounds = contentView()->bounds();
  const auto margins = contentView()->layoutMargins();
  const auto leading = margins.left + (imageView->isHidden() ? 0.f : 40.f);
  imageView->setFrame({margins.left, (bounds.height() - 24) / 2, 24, 24});
  label->setFrame({leading, 4, std::max(0.f, bounds.width() - leading - margins.right),
                   std::max(0.f, bounds.height() - 8)});
}
} // namespace ReManga
