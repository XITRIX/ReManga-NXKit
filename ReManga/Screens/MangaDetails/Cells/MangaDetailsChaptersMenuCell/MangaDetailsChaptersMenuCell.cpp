#include "MangaDetailsChaptersMenuCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsChaptersMenuViewModel::makeCell() const {
  return new_shared<MangaDetailsChaptersMenuCell>();
}
void MangaDetailsChaptersMenuViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<MangaDetailsChaptersMenuCell>(cell)->setup(
      std::static_pointer_cast<MangaDetailsChaptersMenuViewModel>(
          shared_from_this()));
}
MangaDetailsChaptersMenuCell::MangaDetailsChaptersMenuCell() {
  auto weak = weak_from_base<MangaDetailsChaptersMenuCell>();
  auto make = [&](std::string title, std::string image, bool tinted,
                  std::function<void()> action) {
    auto c = tinted ? UIButtonConfiguration::tintedButtonConfiguration()
                    : UIButtonConfiguration::plainButtonConfiguration();
    c.setTitle(title);
    c.setButtonSize(UIButtonConfigurationSize::mini);
    if (!image.empty())
      c.setImage(UIImage::systemImageNamed(image));
    auto button =
        UIButton::buttonWithConfiguration(c, UIAction("", std::move(action)));
    contentView()->addSubview(button);
    return button;
  };
  downloadButton = make(" Скачать", "arrow.down.circle.fill", true, [weak] {
    if (auto self = weak.lock(); self && self->viewModel)
      self->viewModel->downloadButtonTap();
  });
  downloadCancelButton = make("Отмена", "", false, [weak] {
    if (auto self = weak.lock(); self && self->viewModel)
      self->viewModel->downloadCancelTap();
  });
  downloadCancelButton->setTintColor(UIColor::systemRed);
  selectAllButton = make("Выбрать всё", "", false, [weak] {
    if (auto self = weak.lock();
        self && self->viewModel && self->viewModel->selectAll)
      self->viewModel->selectAll();
  });
  revertChaptersButton =
      make("", "text.line.first.and.arrowtriangle.forward", false, [weak] {
        if (auto self = weak.lock(); self && self->viewModel)
          self->viewModel->revertChapters();
      });
  unrevertChaptersButton =
      make("", "text.line.last.and.arrowtriangle.forward", false, [weak] {
        if (auto self = weak.lock(); self && self->viewModel)
          self->viewModel->unrevertChapters();
      });
}
void MangaDetailsChaptersMenuCell::setup(
    const std::shared_ptr<MangaDetailsChaptersMenuViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  auto weak = weak_from_base<MangaDetailsChaptersMenuCell>();
  disposeBag.push_back(vm->downloadState.bind([weak](bool value) {
    if (auto self = weak.lock()) {
      self->download = value;
      self->downloadCancelButton->setHidden(!value);
      self->selectAllButton->setHidden(!value);
      self->revertChaptersButton->setHidden(value);
      self->unrevertChaptersButton->setHidden(value);
      auto c = value ? UIButtonConfiguration::filledButtonConfiguration()
                     : UIButtonConfiguration::tintedButtonConfiguration();
      c.setTitle(" Скачать");
      c.setButtonSize(UIButtonConfigurationSize::mini);
      c.setImage(UIImage::systemImageNamed("arrow.down.circle.fill"));
      self->downloadButton->setConfiguration(c);
      self->setNeedsLayout();
    }
  }));
  disposeBag.push_back(vm->chaptersReverted.bind([weak](bool value) {
    if (auto self = weak.lock()) {
      self->revertChaptersButton->setTintColor(value ? UIColor::tint
                                                     : UIColor::secondaryLabel);
      self->unrevertChaptersButton->setTintColor(value ? UIColor::secondaryLabel
                                                       : UIColor::tint);
    }
  }));
}
NXSize MangaDetailsChaptersMenuCell::sizeThatFits(NXSize size) {
  return {size.width,
          std::max(28.f, downloadButton->sizeThatFits(size).height) + 16};
}
void MangaDetailsChaptersMenuCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  const auto height = std::max(0.f, b.height() - 16);
  // The XIB has two flexible spacers. The leading one belongs to editViews;
  // the one between Download and the sort buttons belongs to nonEditViews.
  // Hiding each collection moves Download between the leading/trailing groups.
  NXFloat trailing = b.width() - m.right;
  auto place = [&](const std::shared_ptr<UIButton> &button) {
    if (button->isHidden())
      return;
    const auto fit = button->sizeThatFits({10000, height});
    trailing -= fit.width;
    button->setFrame(
        {trailing, (height - fit.height) / 2, fit.width, fit.height});
    trailing -= 8;
  };
  place(unrevertChaptersButton);
  place(revertChaptersButton);
  if (download) {
    place(downloadButton);
    place(selectAllButton);
  } else {
    const auto fit = downloadButton->sizeThatFits({10000, height});
    downloadButton->setFrame(
        {m.left, (height - fit.height) / 2, fit.width, fit.height});
  }
  if (!downloadCancelButton->isHidden()) {
    const auto cancel = downloadCancelButton->sizeThatFits({10000, height});
    downloadCancelButton->setFrame(
        {m.left, (height - cancel.height) / 2, cancel.width, cancel.height});
  }
}
} // namespace ReManga
