#include "MangaDetailsDescriptionTextCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsDescriptionTextViewModel::makeCell() const {
  return new_shared<MangaDetailsDescriptionTextCell>();
}
void MangaDetailsDescriptionTextViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<MangaDetailsDescriptionTextCell>(cell)->setup(
      std::static_pointer_cast<MangaDetailsDescriptionTextViewModel>(
          shared_from_this()));
}
MangaDetailsDescriptionTextCell::MangaDetailsDescriptionTextCell() {
  textLabel = new_shared<UILabel>();
  textLabel->setNumberOfLines(4);
  fullTextMeasurement = new_shared<UILabel>();
  fullTextMeasurement->setNumberOfLines(0);
  fullTextMeasurement->setAutolayoutEnabled(false);
  fullTextMeasurement->setHidden(true);
  // The source XIB uses an unconfigured system button, whose intrinsic title
  // metrics differ from UIButtonConfiguration::plainButtonConfiguration().
  expandButton = UIButton::buttonWithType(
      UIButtonType::system,
      UIAction("", [weak = weak_from_base<MangaDetailsDescriptionTextCell>()] {
        if (auto self = weak.lock(); self && self->viewModel)
          self->viewModel->isExpanded.accept(true);
      }));
  expandButton->setTitle("Раскрыть", UIControlState::normal);
  contentView()->addSubview(textLabel);
  contentView()->addSubview(fullTextMeasurement);
  contentView()->addSubview(expandButton);
}
void MangaDetailsDescriptionTextCell::setup(
    const std::shared_ptr<MangaDetailsDescriptionTextViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewCell::setup(vm);
  auto weak = weak_from_base<MangaDetailsDescriptionTextCell>();
  disposeBag.push_back(vm->text.bind([weak](const auto &text) {
    if (auto self = weak.lock()) {
      self->textLabel->setAttributedText(text);
      self->fullTextMeasurement->setAttributedText(text);
      self->invalidateIntrinsicContentSize();
    }
  }));
  disposeBag.push_back(vm->isExpanded.bind([weak](bool value) {
    if (auto self = weak.lock()) {
      self->expanded = value;
      self->textLabel->setNumberOfLines(value ? 0 : 4);
      self->invalidateIntrinsicContentSize();
    }
  }));
}
NXSize MangaDetailsDescriptionTextCell::measure(NXSize size) {
  const auto m = contentView()->layoutMargins();
  const auto width = std::max(0.f, size.width - m.left - m.right);
  const auto visible = textLabel->sizeThatFits({width, 10000});
  if (!expanded) {
    // Measure both variants without invalidating the visible label during layout.
    const auto full = fullTextMeasurement->sizeThatFits({width, 10000});
    showExpand = full.height > visible.height + .1f;
  } else
    showExpand = false;
  expandButton->setHidden(!showExpand);
  return {size.width,
          16 + visible.height +
              (showExpand ? 8 + expandButton->sizeThatFits({width, 1000}).height
                          : 0)};
}
NXSize MangaDetailsDescriptionTextCell::sizeThatFits(NXSize size) {
  return measure(size);
}
void MangaDetailsDescriptionTextCell::layoutSubviews() {
  MvvmCollectionViewCell::layoutSubviews();
  const auto b = contentView()->bounds();
  measure(b.size);
  const auto m = contentView()->layoutMargins();
  const auto width = std::max(0.f, b.width() - m.left - m.right);
  const auto text = textLabel->sizeThatFits({width, 10000});
  textLabel->setFrame({m.left, 8, width, text.height});
  const auto button = expandButton->sizeThatFits({width, 1000});
  expandButton->setFrame(
      {m.left, 8 + text.height + 8, button.width, button.height});
}
} // namespace ReManga
