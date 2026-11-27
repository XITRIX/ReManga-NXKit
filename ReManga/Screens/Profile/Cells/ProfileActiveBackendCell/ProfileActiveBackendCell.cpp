#include "ProfileActiveBackendCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
ProfileActiveBackendViewModel::makeCell() const {
  return new_shared<ProfileActiveBackendCell>();
}
void ProfileActiveBackendViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<ProfileActiveBackendCell>(cell)->setup(
      std::static_pointer_cast<ProfileActiveBackendViewModel>(
          shared_from_this()));
}
ProfileActiveBackendCell::ProfileActiveBackendCell() {
  titleLabel = new_shared<UILabel>();
  detailsLabel = new_shared<UILabel>();
  detailsLabel->setTextColor(UIColor::tint);
  contentView()->addSubview(titleLabel);
  contentView()->addSubview(detailsLabel);
}
void ProfileActiveBackendCell::setup(
    const std::shared_ptr<ProfileActiveBackendViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  std::vector<std::shared_ptr<UIMenuElement>> actions;
  for (const auto &key : vm->backends) {
    auto action = std::make_shared<UIAction>(
        Properties::backendTitle(key),
        [weak = std::weak_ptr<ProfileActiveBackendViewModel>(vm), key] {
          if (auto vm = weak.lock())
            vm->selectBackend(key);
        });
    action->setState(key == Properties::shared().backendKey.value()
                         ? UIMenuElementState::on
                         : UIMenuElementState::off);
    actions.push_back(action);
  }
  setAccessories(
      {UICellAccessory::popUpMenu(UIMenu::menuWithTitle("", actions))});
  auto weak = weak_from_base<ProfileActiveBackendCell>();
  disposeBag.push_back(vm->title.bind([weak](const auto &text) {
    if (auto self = weak.lock())
      self->titleLabel->setText(text);
  }));
  disposeBag.push_back(vm->detailsTitle.bind([weak](const auto &text) {
    if (auto self = weak.lock()) {
      self->detailsLabel->setText(text);
      self->setNeedsLayout();
    }
  }));
}
NXSize ProfileActiveBackendCell::sizeThatFits(NXSize size) {
  return {size.width,
          std::max(44.f, titleLabel->sizeThatFits({size.width, 1000}).height)};
}
void ProfileActiveBackendCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  const auto detail = detailsLabel->sizeThatFits({b.width(), 1000});
  detailsLabel->setFrame(
      {b.width() - m.right - detail.width, 0, detail.width, b.height()});
  titleLabel->setFrame(
      {m.left, 0,
       std::max(0.f, b.width() - m.left - m.right - detail.width - 16),
       b.height()});
}
} // namespace ReManga
