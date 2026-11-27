#include "MangaDetailsSelectorCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsSelectorViewModel::makeCell() const {
  return new_shared<MangaDetailsSelectorCell>();
}
void MangaDetailsSelectorViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<MangaDetailsSelectorCell>(cell)->setup(
      std::static_pointer_cast<MangaDetailsSelectorViewModel>(
          shared_from_this()));
}
MangaDetailsSelectorCell::MangaDetailsSelectorCell() {
  segmentControl = new_shared<UISegmentedControl>();
  contentView()->addSubview(segmentControl);
  segmentControl->addAction(
      UIAction("",
               [weak = weak_from_base<MangaDetailsSelectorCell>()] {
                 if (auto self = weak.lock(); self && self->viewModel)
                   self->viewModel->selected.accept(
                       self->segmentControl->selectedSegmentIndex());
               }),
      UIControlEvent::valueChanged);
}
void MangaDetailsSelectorCell::setup(
    const std::shared_ptr<MangaDetailsSelectorViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewCell::setup(vm);
  auto weak = weak_from_base<MangaDetailsSelectorCell>();
  disposeBag.push_back(vm->segments.bind([weak](const auto &values) {
    if (auto self = weak.lock()) {
      self->segmentControl->removeAllSegments();
      for (size_t i = 0; i < values.size(); ++i)
        self->segmentControl->insertSegmentWithTitle(values[i], int(i));
    }
  }));
  disposeBag.push_back(vm->selected.bind([weak](int index) {
    if (auto self = weak.lock())
      self->segmentControl->setSelectedSegmentIndex(index);
  }));
}
NXSize MangaDetailsSelectorCell::sizeThatFits(NXSize size) {
  return {size.width, segmentControl->sizeThatFits(size).height + 16};
}
void MangaDetailsSelectorCell::layoutSubviews() {
  MvvmCollectionViewCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  segmentControl->setFrame({m.left, 0,
                            std::max(0.f, b.width() - m.left - m.right),
                            std::max(0.f, b.height() - 16)});
}
} // namespace ReManga
