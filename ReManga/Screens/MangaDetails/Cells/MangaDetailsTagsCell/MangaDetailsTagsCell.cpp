#include "MangaDetailsTagsCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsTagsViewModel::makeCell() const {
  return new_shared<MangaDetailsTagsCell>();
}
void MangaDetailsTagsViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &c) {
  std::dynamic_pointer_cast<MangaDetailsTagsCell>(c)->setup(
      std::static_pointer_cast<MangaDetailsTagsViewModel>(shared_from_this()));
}
MangaDetailsTagsCell::MangaDetailsTagsCell() {
  tagListView = new_shared<TagListView>();
  contentView()->addSubview(tagListView);
  tagListView->tagPressed =
      [weak = weak_from_base<MangaDetailsTagsCell>()](size_t i) {
        if (auto self = weak.lock(); self && self->viewModel) {
          if (self->cropped && i == 5) {
            self->viewModel->isExpanded.accept(true);
            return;
          }
          const auto &tags = self->viewModel->tags.value();
          if (i < tags.size() && self->viewModel->tagSelected)
            self->viewModel->tagSelected(tags[i]);
        }
      };
}
void MangaDetailsTagsCell::setup(
    const std::shared_ptr<MangaDetailsTagsViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewCell::setup(vm);
  auto weak = weak_from_base<MangaDetailsTagsCell>();
  disposeBag.push_back(vm->tags.bind([weak](const auto &) {
    if (auto self = weak.lock())
      self->updateTags();
  }));
  disposeBag.push_back(vm->isExpanded.bind([weak](bool) {
    if (auto self = weak.lock())
      self->updateTags();
  }));
}
void MangaDetailsTagsCell::updateTags() {
  tagListView->removeAllTags();
  auto tags = viewModel->tags.value();
  cropped = !viewModel->isExpanded.value() && tags.size() > 6;
  const auto count = cropped ? 5 : tags.size();
  for (size_t i = 0; i < count; ++i)
    tagListView->addTag(tags[i].name);
  if (cropped) {
    auto tag = tagListView->addTag("+ ещё " + std::to_string(tags.size() - 5));
    auto c = *tag->configuration();
    c.setBaseForegroundColor(UIColor::white);
    tag->setConfiguration(c);
    tag->setBackgroundColor(UIColor::tint);
  }
  invalidateIntrinsicContentSize();
}
NXSize MangaDetailsTagsCell::sizeThatFits(NXSize size) {
  const auto m = contentView()->layoutMargins();
  return {
      size.width,
      tagListView
          ->sizeThatFits({std::max(0.f, size.width - m.left - m.right), 10000})
          .height};
}
void MangaDetailsTagsCell::layoutSubviews() {
  MvvmCollectionViewCell::layoutSubviews();
  const auto m = contentView()->layoutMargins();
  tagListView->setFrame(
      {m.left, 0,
       std::max(0.f, contentView()->bounds().width() - m.left - m.right),
       contentView()->bounds().height()});
}
} // namespace ReManga
