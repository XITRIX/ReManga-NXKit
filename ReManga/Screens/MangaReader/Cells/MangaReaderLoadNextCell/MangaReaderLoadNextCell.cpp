#include "MangaReaderLoadNextCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaReaderLoadNextViewModel::makeCell() const {
  return new_shared<MangaReaderLoadNextCell>();
}
void MangaReaderLoadNextViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &c) {
  std::dynamic_pointer_cast<MangaReaderLoadNextCell>(c)->setup(
      std::static_pointer_cast<MangaReaderLoadNextViewModel>(
          shared_from_this()));
}
MangaReaderLoadNextCell::MangaReaderLoadNextCell() {
  titleLabel = new_shared<UILabel>();
  titleLabel->setFont(UIFont::systemFontOfSize(17, UIFontWeightSemibold));
  titleLabel->setNumberOfLines(0);
  titleLabel->setTextAlignment(NSTextAlignment::center);
  contentView()->addSubview(titleLabel);
}
void MangaReaderLoadNextCell::setup(
    const std::shared_ptr<MangaReaderLoadNextViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewCell::setup(vm);
  disposeBag.push_back(vm->nextAvailable.bind(
      [weak = weak_from_base<MangaReaderLoadNextCell>()](bool available) {
        if (auto self = weak.lock()) {
          self->nextText = available
                               ? "Потяните, что бы загрузить следующую главу"
                               : "Потяните, что бы закрыть";
          self->titleLabel->setText(self->nextText);
        }
      }));
}
void MangaReaderLoadNextCell::didMoveToSuperview() {
  MvvmCollectionViewCell::didMoveToSuperview();
  if (auto old = observedPan.lock())
    old->removeTarget(target);
  observedPan.reset();
  collectionView.reset();
  for (auto parent = superview().lock(); parent;
       parent = parent->superview().lock())
    if (auto c = std::dynamic_pointer_cast<UICollectionView>(parent)) {
      collectionView = c;
      auto pan = c->panGestureRecognizer();
      observedPan = pan;
      target = pan->addTarget(
          shared_from_this(),
          [weak = weak_from_base<MangaReaderLoadNextCell>()](auto gesture) {
            if (auto self = weak.lock())
              self->panGesture(gesture);
          });
      break;
    }
}
void MangaReaderLoadNextCell::panGesture(
    const std::shared_ptr<UIGestureRecognizer> &gesture) {
  auto collection = collectionView.lock();
  if (!collection)
    return;
  const auto state = gesture->state();
  if (state == UIGestureRecognizerState::changed) {
    const auto max =
        collection->contentSize().height - collection->bounds().height() +
        collection->contentInset().bottom + collection->layoutMargins().bottom;
    bottomConstraint = std::max(0.f, collection->contentOffset().y - max);
    titleLabel->setText(bottomConstraint > 100 ? "Отпустите" : nextText);
    setNeedsLayout();
  } else if (state == UIGestureRecognizerState::ended ||
             state == UIGestureRecognizerState::cancelled ||
             state == UIGestureRecognizerState::failed) {
    const bool load =
        state == UIGestureRecognizerState::ended && bottomConstraint > 100;
    titleLabel->setText(nextText);
    if (load && viewModel && viewModel->loadNext)
      viewModel->loadNext();
    UIView::animate(.3, [weak = weak_from_base<MangaReaderLoadNextCell>()] {
      if (auto self = weak.lock()) {
        self->bottomConstraint = 0;
        self->setNeedsLayout();
        self->layoutIfNeeded();
      }
    });
  }
}
void MangaReaderLoadNextCell::layoutSubviews() {
  MvvmCollectionViewCell::layoutSubviews();
  const auto margins = contentView()->layoutMargins();
  // The XIB holds the inner view's top at zero and moves its bottom downward.
  // The title remains centered in that expanding pull pocket.
  titleLabel->setFrame({margins.left, 0,
                        std::max(0.f, contentView()->bounds().width() -
                                          margins.left - margins.right),
                        contentView()->bounds().height() + bottomConstraint});
}
} // namespace ReManga
