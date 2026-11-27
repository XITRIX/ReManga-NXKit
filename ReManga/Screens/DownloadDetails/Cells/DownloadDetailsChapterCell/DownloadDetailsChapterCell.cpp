#include "DownloadDetailsChapterCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
DownloadDetailsChapterViewModel::makeCell() const {
  return new_shared<DownloadDetailsChapterCell>();
}
void DownloadDetailsChapterViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &c) {
  std::dynamic_pointer_cast<DownloadDetailsChapterCell>(c)->setup(
      std::static_pointer_cast<DownloadDetailsChapterViewModel>(
          shared_from_this()));
}
DownloadDetailsChapterCell::DownloadDetailsChapterCell() {
  tomeLabel = new_shared<UILabel>();
  tomeLabel->setFont(UIFont::boldSystemFontOfSize(17));
  tomeLabel->setTextColor(UIColor::secondaryLabel);
  titleLabel = new_shared<UILabel>();
  titleLabel->setFont(UIFont::systemFontOfSize(15));
  progress = new_shared<RoundedProgress>();
  for (auto v :
       std::vector<std::shared_ptr<UIView>>{tomeLabel, titleLabel, progress})
    contentView()->addSubview(v);
}
void DownloadDetailsChapterCell::setup(
    const std::shared_ptr<DownloadDetailsChapterViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  tomeLabel->setText(vm->model.tome);
  titleLabel->setText("Глава " + vm->model.number);
  disposeBag.push_back(vm->progress.bind(
      [weak = weak_from_base<DownloadDetailsChapterCell>()](auto value) {
        if (auto self = weak.lock()) {
          const bool inProgress = value && *value < 1;
          self->progress->setHidden(!inProgress);
          self->progress->setProgress(value.value_or(0));
          self->setAccessories(
              inProgress ? std::vector<UICellAccessory>{}
                         : std::vector{UICellAccessory::disclosureIndicator()});
          self->titleLabel->setTextColor(inProgress ? UIColor::secondaryLabel
                                                    : UIColor::label);
          self->setNeedsLayout();
        }
      }));
}
NXSize DownloadDetailsChapterCell::sizeThatFits(NXSize s) {
  return {s.width,
          std::max(44.f, 16 + std::max(tomeLabel->sizeThatFits(s).height,
                                       titleLabel->sizeThatFits(s).height))};
}
void DownloadDetailsChapterCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  const auto tome = tomeLabel->sizeThatFits({b.width(), 1000});
  tomeLabel->setFrame(
      {m.left, (b.height() - tome.height) / 2, tome.width, tome.height});
  const auto x = m.left + tome.width + 16;
  titleLabel->setFrame(
      {x, 0,
       std::max(0.f, b.width() - m.right - x - (progress->isHidden() ? 0 : 40)),
       b.height()});
  progress->setFrame({b.width() - m.right - 24, (b.height() - 24) / 2, 24, 24});
}
} // namespace ReManga
