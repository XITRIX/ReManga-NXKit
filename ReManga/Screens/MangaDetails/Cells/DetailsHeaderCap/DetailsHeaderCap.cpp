#include "DetailsHeaderCap.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
DetailsHeaderCapViewModel::makeCell() const {
  return new_shared<DetailsHeaderCap>();
}
void DetailsHeaderCapViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<DetailsHeaderCap>(cell)->setup(
      std::static_pointer_cast<DetailsHeaderCapViewModel>(shared_from_this()));
}
DetailsHeaderCap::DetailsHeaderCap() {
  cardView = new_shared<UIView>();
  cardView->setBackgroundColor(UIColor::tertiarySystemFill);
  cardView->layer()->setCornerRadius(16);
  cardView->layer()->setCornerCurve(CALayerCornerCurve::continuous);
  contentView()->addSubview(cardView);
  const std::array<std::string, 4> names = {
      "star.circle.fill", "heart.circle.fill", "eye.circle.fill",
      "book.circle.fill"};
  for (size_t i = 0; i < 4; ++i) {
    labels[i] = new_shared<UILabel>();
    labels[i]->setFont(UIFont::systemFontOfSize(13, UIFontWeightMedium));
    icons[i] = new_shared<UIImageView>(UIImage::systemImageNamed(names[i]));
    icons[i]->setContentMode(UIViewContentMode::scaleAspectFit);
    icons[i]->setTintColor(UIColor::label);
    cardView->addSubview(icons[i]);
    cardView->addSubview(labels[i]);
  }
}
void DetailsHeaderCap::setup(
    const std::shared_ptr<DetailsHeaderCapViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewCell::setup(vm);
  const std::array<BehaviorRelay<std::string> *, 4> values = {
      &vm->rating, &vm->likes, &vm->sees, &vm->bookmarks};
  for (size_t i = 0; i < 4; ++i)
    disposeBag.push_back(values[i]->bind(
        [weak = weak_from_base<DetailsHeaderCap>(), i](const auto &text) {
          if (auto self = weak.lock()) {
            self->labels[i]->setText(text);
            self->setNeedsLayout();
          }
        }));
}
NXSize DetailsHeaderCap::sizeThatFits(NXSize size) { return {size.width, 60}; }
void DetailsHeaderCap::layoutSubviews() {
  MvvmCollectionViewCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  cardView->setFrame({m.left, 0, std::max(0.f, b.width() - m.left - m.right),
                      std::max(0.f, b.height() - 16)});
  std::array<NXFloat, 4> widths;
  NXFloat sum = 0;
  for (size_t i = 0; i < 4; ++i) {
    widths[i] = 30 + labels[i]->sizeThatFits({10000, 1000}).width;
    sum += widths[i];
  }
  const auto available = std::max(0.f, cardView->bounds().width() - 16);
  NXFloat x = 8;
  for (size_t i = 0; i < 4; ++i) {
    const auto allocated = sum > 0 ? available * widths[i] / sum : 0;
    const auto begin = x + (allocated - widths[i]) / 2;
    icons[i]->setFrame({begin, (cardView->bounds().height() - 24) / 2, 24, 24});
    labels[i]->setFrame(
        {begin + 30, 0, widths[i] - 30, cardView->bounds().height()});
    x += allocated;
  }
}
} // namespace ReManga
