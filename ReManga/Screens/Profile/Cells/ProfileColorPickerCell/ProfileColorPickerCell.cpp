#include "ProfileColorPickerCell.h"
#include "Classes/Extensions/UIView+UIViewController.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
ProfileColorPickerViewModel::makeCell() const {
  return new_shared<ProfileColorPickerCell>();
}
void ProfileColorPickerViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<ProfileColorPickerCell>(cell)->setup(
      std::static_pointer_cast<ProfileColorPickerViewModel>(
          shared_from_this()));
}
class ProfileColorPickerCell::Delegates
    : public UIColorPickerViewControllerDelegate {
public:
  void colorPickerViewControllerDidSelectColor(
      const std::shared_ptr<UIColorPickerViewController> &, UIColor color,
      bool continuously) override {
    Properties::shared().setTintColor(color, !continuously);
  }
};
ProfileColorPickerCell::ProfileColorPickerCell() {
  scrollView = new_shared<UIScrollView>();
  scrollView->setShowsHorizontalScrollIndicator(false);
  scrollView->setContentInsetAdjustmentBehavior(
      UIScrollViewContentInsetAdjustmentBehavior::never);
  scrollView->setClipsToBounds(true);
  colorsStack = new_shared<UIView>();
  scrollView->addSubview(colorsStack);
  contentView()->addSubview(scrollView);
  const std::vector<UIColor> colors = {
      UIColor::systemBlue,  UIColor::systemPurple, UIColor::systemPink,
      UIColor::systemRed,   UIColor::systemOrange, UIColor::systemYellow,
      UIColor::systemGreen, UIColor::systemCyan};
  auto picker = new_shared<UIControl>();
  auto wheel =
      new_shared<UIImageView>(UIImage::fromRes("icons/ColorWheel.png", 1));
  wheel->setFrame({0, 0, 38, 38});
  picker->addSubview(wheel);
  picker->addAction(UIAction("",
                             [weak = weak_from_base<ProfileColorPickerCell>()] {
                               if (auto self = weak.lock())
                                 self->colorPicker();
                             }),
                    UIControlEvent::touchUpInside);
  colorViews.push_back(picker);
  colorsStack->addSubview(picker);
  for (const auto &color : colors) {
    auto view = new_shared<UIControl>();
    view->setBackgroundColor(color);
    view->addAction(
        UIAction("", [color] { Properties::shared().setTintColor(color); }),
        UIControlEvent::touchUpInside);
    colorViews.push_back(view);
    colorsStack->addSubview(view);
  }
  for (const auto &view : colorViews) {
    view->layer()->setCornerRadius(19);
    view->layer()->setBorderWidth(1);
    view->layer()->setBorderColor(UIColor::label);
  }
}
void ProfileColorPickerCell::setup(
    const std::shared_ptr<ProfileColorPickerViewModel> &vm) {
  MvvmCollectionViewListCell::setup(vm);
}
NXSize ProfileColorPickerCell::sizeThatFits(NXSize size) {
  return {size.width, 54};
}
void ProfileColorPickerCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  scrollView->setFrame(contentView()->bounds());
  const auto m = contentView()->layoutMargins();
  scrollView->setContentInset({0, m.left, 0, m.right});
  const auto width =
      NXFloat(colorViews.size()) * 38 + NXFloat(colorViews.size() - 1) * 16;
  colorsStack->setFrame({0, 0, width, 54});
  scrollView->setContentSize({width, 54});
  for (size_t i = 0; i < colorViews.size(); ++i)
    colorViews[i]->setFrame({NXFloat(i) * 54, 8, 38, 38});
}
void ProfileColorPickerCell::colorPicker() {
  auto picker = new_shared<UIColorPickerViewController>();
  picker->setSelectedColor(Properties::shared().tintColor.value());
  if (!delegates)
    delegates = std::make_shared<Delegates>();
  picker->delegate = delegates;
  if (auto controller = ReManga::viewController(shared_from_this()))
    controller->present(picker, true);
}
} // namespace ReManga
