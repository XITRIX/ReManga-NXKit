#include "MangaReaderPageCell.h"
#include <DispatchQueue.h>
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaReaderPageViewModel::makeCell() const {
  return new_shared<MangaReaderPageCell>();
}
void MangaReaderPageViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &c) {
  std::dynamic_pointer_cast<MangaReaderPageCell>(c)->setup(
      std::static_pointer_cast<MangaReaderPageViewModel>(shared_from_this()));
}
MangaReaderPageCell::MangaReaderPageCell() {
  imageView = new_shared<UIImageView>();
  imageView->setContentMode(UIViewContentMode::scaleAspectFill);
  imageView->setClipsToBounds(true);
  contentView()->addSubview(imageView);
  activityView =
      new_shared<UIActivityIndicatorView>(UIActivityIndicatorViewStyle::large);
  contentView()->addSubview(activityView);
}
void MangaReaderPageCell::setup(
    const std::shared_ptr<MangaReaderPageViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewCell::setup(vm);
  // Cached images can correct the aspect ratio before the collection attaches
  // this cell. Invalidate once attached, and skip the relay's initial value.
  disposeBag.push_back(vm->imageSize.bind(
      [weak = weak_from_base<MangaReaderPageCell>()](auto) {
        DispatchQueue::main()->async([weak] {
          if (auto self = weak.lock())
            self->invalidateIntrinsicContentSize();
        });
      }, false));
  disposeBag.push_back(vm->imageUrl.bind(
      [weak = weak_from_base<MangaReaderPageCell>()](const auto &url) {
        if (auto self = weak.lock()) {
          const auto ticket = ++self->generation;
          self->imageView->setImage(nullptr);
          self->activityView->startAnimating();
          self->viewModel->services->image(url, [weak, ticket](auto result) {
            if (auto self = weak.lock(); self && ticket == self->generation) {
              self->activityView->stopAnimating();
              if (result) {
                self->imageView->setImage(result.value);
                const auto size = result.value->size();
                if (size.width > 0 && size.height > 0) {
                  const auto old = self->viewModel->imageSize.value();
                  if (old.width <= 0 || old.height <= 0 ||
                      std::abs(size.height / size.width -
                               old.height / old.width) > .0001f)
                    self->viewModel->imageSize.accept(size);
                }
              }
            }
          });
        }
      }));
}
void MangaReaderPageCell::prepareForReuse() {
  ++generation;
  MvvmCollectionViewCell::prepareForReuse();
  imageView->setImage(nullptr);
  activityView->stopAnimating();
}
void MangaReaderPageCell::layoutSubviews() {
  MvvmCollectionViewCell::layoutSubviews();
  const auto bounds = contentView()->bounds();
  imageView->setFrame(bounds);
  const auto spinner = activityView->sizeThatFits(bounds.size);
  activityView->setFrame({(bounds.width() - spinner.width) / 2,
                          (bounds.height() - spinner.height) / 2,
                          spinner.width, spinner.height});
}
} // namespace ReManga
