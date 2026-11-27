#include "MangaCell.h"
using namespace NXKit;
namespace ReManga {
MangaCell::MangaCell(std::shared_ptr<Services> services)
    : services(std::move(services)) {
  titleLabel = new_shared<UILabel>();
  titleLabel->setFont(UIFont::systemFontOfSize(12, UIFontWeightSemibold));
  titleLabel->setNumberOfLines(2);
  imageView = new_shared<UIImageView>();
  imageView->setContentMode(UIViewContentMode::scaleAspectFill);
  imageView->setClipsToBounds(true);
  imageView->setBackgroundColor(UIColor::secondarySystemBackground);
  imageView->layer()->setCornerRadius(12);
  imageView->layer()->setCornerCurve(CALayerCornerCurve::continuous);
  activityIndicator =
      new_shared<UIActivityIndicatorView>(UIActivityIndicatorViewStyle::large);
  bookmarkHolderView = new_shared<UIBlurView>();
  bookmarkHolderView->layer()->setCornerRadius(8);
  bookmarkHolderView->layer()->setCornerCurve(CALayerCornerCurve::continuous);
  bookmarkHolderView->setClipsToBounds(true);
  bookmarkHolderView->setHidden(true);
  bookmarkLabel = new_shared<UILabel>();
  bookmarkLabel->setFont(UIFont::systemFontOfSize(13, UIFontWeightSemibold));
  bookmarkHolderView->addSubview(bookmarkLabel);
  for (const auto &child : std::vector<std::shared_ptr<UIView>>{
           imageView, activityIndicator, bookmarkHolderView, titleLabel})
    contentView()->addSubview(child);
}
void MangaCell::setup(const std::shared_ptr<MangaCellViewModel> &model) {
  disposeBag.clear();
  auto weak = weak_from_base<MangaCell>();
  disposeBag.push_back(model->title.bind([weak](const auto &value) {
    if (auto cell = weak.lock())
      cell->titleLabel->setText(value);
  }));
  disposeBag.push_back(model->img.bind([weak](const auto &value) {
    if (auto cell = weak.lock()) {
      const auto generation = ++cell->imageGeneration;
      cell->imageView->setImage(nullptr);
      cell->activityIndicator->startAnimating();
      cell->services->image(value, [weak, generation](auto result) {
        if (auto cell = weak.lock();
            cell && generation == cell->imageGeneration) {
          cell->activityIndicator->stopAnimating();
          if (result)
            cell->imageView->setImage(result.value);
        }
      });
    }
  }));
  disposeBag.push_back(model->bookmark.bind([weak](const auto &value) {
    if (auto cell = weak.lock()) {
      cell->bookmarkHolderView->setHidden(!value);
      cell->bookmarkLabel->setText(value.value_or(""));
      cell->setNeedsLayout();
    }
  }));
  disposeBag.push_back(model->newChapterType.bind([weak](const auto &value) {
    if (auto cell = weak.lock()) {
      cell->type = value;
      cell->imageView->layer()->setBorderWidth(value ? 1 : 0);
      cell->applyBorderType();
    }
  }));
}
void MangaCell::prepareForReuse() {
  UICollectionViewCell::prepareForReuse();
  disposeBag.clear();
  ++imageGeneration;
  imageView->setImage(nullptr);
  activityIndicator->stopAnimating();
}
void MangaCell::layoutSubviews() {
  UICollectionViewCell::layoutSubviews();
  const auto bounds = contentView()->bounds();
  const auto coverHeight = bounds.width() * 1.41f;
  imageView->setFrame({0, 0, bounds.width(), coverHeight});
  const auto spinner = activityIndicator->sizeThatFits({});
  activityIndicator->setFrame({(bounds.width() - spinner.width) / 2,
                               (coverHeight - spinner.height) / 2,
                               spinner.width, spinner.height});
  // The XIB stack has bottom <= root.bottom, so its caption keeps its
  // intrinsic height rather than stretching into the flow item's extra 42.
  const auto captionWidth = std::max(0.f, bounds.width() - 8);
  const auto caption = titleLabel->sizeThatFits({captionWidth, 10000});
  titleLabel->setFrame({4, coverHeight + 4, captionWidth, caption.height});
  const auto badge =
      bookmarkLabel->sizeThatFits({std::max(0.f, bounds.width() - 24), 1000});
  bookmarkHolderView->setFrame(
      {4, coverHeight - badge.height - 8, badge.width + 16, badge.height + 4});
  bookmarkLabel->setFrame({8, 2, badge.width, badge.height});
}
void MangaCell::applyBorderType() {
  std::optional<UIColor> color;
  if (type)
    color =
        (*type == MangaCellViewModel::NewChapterType::free ? UIColor::systemBlue
                                                           : UIColor::systemRed)
            .withAlphaComponent(.6);
  imageView->layer()->setBorderColor(color);
}
void MangaCell::traitCollectionDidChange(
    std::shared_ptr<UITraitCollection> previous) {
  UICollectionViewCell::traitCollectionDidChange(previous);
  applyBorderType();
}
} // namespace ReManga
