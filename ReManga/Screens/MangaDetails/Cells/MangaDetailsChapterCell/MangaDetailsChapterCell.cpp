#include "MangaDetailsChapterCell.h"
#include "Utils/Extensions/Date+Extensions.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsChapterViewModel::makeCell() const {
  return new_shared<MangaDetailsChapterCell>();
}
void MangaDetailsChapterViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<MangaDetailsChapterCell>(cell)->setup(
      std::static_pointer_cast<MangaDetailsChapterViewModel>(
          shared_from_this()));
}
void MangaDetailsChapterViewModel::prepare(const Chapter &value) {
  model = value;
  id.accept(value.id);
  tome.accept(value.tome);
  chapter.accept(value.number);
  team.accept(value.team);
  date.accept(displayDate(value.date));
  isReaded.accept(value.isReaded);
  isLiked.accept(value.isLiked);
  isAvailable.accept(value.isAvailable);
  unlocked.accept(value.price ? std::optional(value.isAvailable)
                              : std::nullopt);
}
MangaDetailsChapterCell::MangaDetailsChapterCell() {
  setAccessories(
      {UICellAccessory::disclosureIndicator(), UICellAccessory::multiselect()});
  tomeLabel = new_shared<UILabel>();
  tomeLabel->setFont(UIFont::systemFontOfSize(17, UIFontWeightBold));
  tomeLabel->setTextColor(UIColor::secondaryLabel);
  nameLabel = new_shared<UILabel>();
  nameLabel->setFont(UIFont::systemFontOfSize(15));
  dateLabel = new_shared<UILabel>();
  dateLabel->setFont(UIFont::systemFontOfSize(13));
  dateLabel->setTextColor(UIColor::tertiaryLabel);
  teamLabel = new_shared<UILabel>();
  teamLabel->setFont(UIFont::systemFontOfSize(13));
  teamLabel->setTextColor(UIColor::tertiaryLabel);
  lockImageView = new_shared<UIImageView>();
  heartImageView =
      new_shared<UIImageView>(UIImage::systemImageNamed("heart.fill"));
  downloadedImageView = new_shared<UIImageView>(
      UIImage::systemImageNamed("square.and.arrow.down.fill"));
  heartImageView->setTintColor(UIColor::systemPink);
  downloadedImageView->setTintColor(UIColor::systemGreen);
  for (auto image : {lockImageView, heartImageView, downloadedImageView}) {
    image->setContentMode(UIViewContentMode::scaleAspectFit);
    image->setHidden(true);
  }
  downloadProgressView = new_shared<RoundedProgress>();
  downloadProgressView->setTrackTint(UIColor(170, 170, 170));
  downloadProgressView->setHidden(true);
  for (auto child : std::vector<std::shared_ptr<UIView>>{
           tomeLabel, nameLabel, dateLabel, teamLabel, lockImageView,
           heartImageView, downloadedImageView, downloadProgressView})
    contentView()->addSubview(child);
}
void MangaDetailsChapterCell::setup(
    const std::shared_ptr<MangaDetailsChapterViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  auto weak = weak_from_base<MangaDetailsChapterCell>();
  disposeBag.push_back(vm->tome.bind([weak](const auto &text) {
    if (auto self = weak.lock())
      self->tomeLabel->setText(text);
  }));
  disposeBag.push_back(vm->chapter.bind([weak](const auto &text) {
    if (auto self = weak.lock())
      self->nameLabel->setText("Глава " + text);
  }));
  disposeBag.push_back(vm->date.bind([weak](const auto &text) {
    if (auto self = weak.lock()) {
      self->dateLabel->setText(text);
      self->dateLabel->setHidden(text.empty());
    }
  }));
  disposeBag.push_back(vm->team.bind([weak](const auto &text) {
    if (auto self = weak.lock()) {
      self->teamLabel->setText(text);
      self->teamLabel->setHidden(text.empty());
    }
  }));
  disposeBag.push_back(vm->isReaded.bind([weak](bool value) {
    if (auto self = weak.lock())
      self->nameLabel->setTextColor(value ? UIColor::secondaryLabel
                                          : UIColor::label);
  }));
  disposeBag.push_back(vm->isLiked.bind([weak](bool value) {
    if (auto self = weak.lock())
      self->heartImageView->setHidden(!value);
  }));
  disposeBag.push_back(vm->unlocked.bind([weak](const auto &value) {
    if (auto self = weak.lock()) {
      self->lockImageView->setHidden(!value);
      if (value) {
        self->lockImageView->setImage(
            UIImage::systemImageNamed(*value ? "lock.open.fill" : "lock.fill"));
        self->lockImageView->setTintColor(*value ? UIColor::systemGreen
                                                 : UIColor::label);
      }
      self->updateEditingAccessories();
    }
  }));
  disposeBag.push_back(vm->loadingProgress.bind([weak](const auto &value) {
    if (auto self = weak.lock()) {
      self->downloadProgressView->setHidden(!value || *value >= 1);
      self->downloadProgressView->setProgress(value.value_or(0));
      self->downloadedImageView->setHidden(!value || *value < 1);
      self->updateEditingAccessories();
    }
  }));
}
void MangaDetailsChapterCell::updateEditingAccessories() {
  std::vector<UICellAccessory> accessories{UICellAccessory::disclosureIndicator(
      UICellAccessory::Displayed::whenNotEditing)};
  if (viewModel && !viewModel->loadingProgress.value() &&
      viewModel->unlocked.value() != false)
    accessories.push_back(
        UICellAccessory::multiselect(UICellAccessory::Displayed::whenEditing));
  setAccessories(std::move(accessories));
}
NXFloat MangaDetailsChapterCell::titleRowHeight() {
  auto height = nameLabel->sizeThatFits({10000, 1000}).height;
  // The XIB constrains each icon's width to 12, leaving its intrinsic height
  // in the horizontal title stack. Hidden arranged icons do not participate.
  for (auto image : {lockImageView, heartImageView, downloadedImageView})
    if (!image->isHidden() && image->image())
      height = std::max(height, image->sizeThatFits({12, 1000}).height);
  return height;
}
NXSize MangaDetailsChapterCell::sizeThatFits(NXSize size) {
  const auto a = titleRowHeight();
  const auto c = std::max(
      dateLabel->isHidden() ? 0.f
                            : dateLabel->sizeThatFits({10000, 1000}).height,
      teamLabel->isHidden() ? 0.f
                            : teamLabel->sizeThatFits({10000, 1000}).height);
  auto height = std::max(tomeLabel->sizeThatFits({10000, 1000}).height,
                         a + (c ? 4 + c : 0));
  if (!downloadProgressView->isHidden())
    height = std::max(height, 24.f); // XIB's progress-view height constraint.
  return {size.width, height + 16};
}
void MangaDetailsChapterCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  const auto tome = tomeLabel->sizeThatFits({10000, 1000});
  tomeLabel->setFrame(
      {m.left, (b.height() - tome.height) / 2, tome.width, tome.height});
  const auto x = m.left + tome.width + 16;
  const auto name =
      nameLabel->sizeThatFits({std::max(0.f, b.width() - x - m.right), 1000});
  const auto date = dateLabel->sizeThatFits({10000, 1000}),
             team = teamLabel->sizeThatFits({10000, 1000});
  const auto bottom = std::max(dateLabel->isHidden() ? 0.f : date.height,
                               teamLabel->isHidden() ? 0.f : team.height);
  const auto titleHeight = titleRowHeight();
  const auto top = (b.height() - titleHeight - (bottom ? 4 + bottom : 0)) / 2;
  nameLabel->setFrame({x, top, name.width, titleHeight});
  NXFloat iconX = x + name.width + 8;
  for (auto image : {lockImageView, heartImageView, downloadedImageView})
    if (!image->isHidden()) {
      const auto imageHeight = image->sizeThatFits({12, 1000}).height;
      image->setFrame(
          {iconX, top + (titleHeight - imageHeight) / 2, 12, imageHeight});
      iconX += 20;
    }
  // The XIB's secondary horizontal stack is team, then date (spacing 8).
  teamLabel->setFrame({x, top + titleHeight + 4, team.width, team.height});
  dateLabel->setFrame({x + (teamLabel->isHidden() ? 0 : team.width + 8),
                       top + titleHeight + 4, date.width, date.height});
  downloadProgressView->setFrame(
      {b.width() - m.right - 24, (b.height() - 24) / 2, 24, 24});
}
} // namespace ReManga
