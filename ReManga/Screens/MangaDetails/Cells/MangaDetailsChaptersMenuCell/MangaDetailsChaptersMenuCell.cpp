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
  auto make = [&](std::string title, std::string image, bool isDownload,
                  std::function<void()> action) {
    auto c = isDownload ? UIButtonConfiguration::tintedButtonConfiguration()
                        : UIButtonConfiguration::plainButtonConfiguration();
    c.setTitle(title);
    c.setButtonSize(UIButtonConfigurationSize::mini);
    if (!image.empty())
      c.setImage(UIImage::systemImageNamed(image));
    auto button =
        UIButton::buttonWithConfiguration(c, UIAction("", std::move(action)));
    if (isDownload) {
      contentView()->addSubview(button);
    } else {
      // The XIB stack collapses the slot to zero width. Clip the reveal
      // without reflowing or scaling the button's label and symbol.
      auto slot = new_shared<UIView>();
      slot->setClipsToBounds(true);
      slot->addSubview(button);
      contentView()->addSubview(slot);
    }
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
  setDownloadMode(vm->downloadState.value(), false);
  disposeBag.push_back(vm->downloadState.bind(
      [weak](bool value) {
        if (auto self = weak.lock(); self && self->download != value)
          self->setDownloadMode(value, self->window() != nullptr);
      },
      false));
  disposeBag.push_back(vm->chaptersReverted.bind([weak](bool value) {
    if (auto self = weak.lock()) {
      self->revertChaptersButton->setTintColor(value ? UIColor::tint
                                                     : UIColor::secondaryLabel);
      self->unrevertChaptersButton->setTintColor(value ? UIColor::secondaryLabel
                                                       : UIColor::tint);
    }
  }));
}
void MangaDetailsChaptersMenuCell::setDownloadMode(bool editing,
                                                   bool animated) {
  // The model alpha removes outgoing controls from hit testing immediately.
  // Leave their presentation visible until the fade finishes.
  auto update = [&] {
    for (auto &button : {downloadCancelButton, selectAllButton})
      button->superview().lock()->setAlpha(editing ? 1 : 0);
    for (auto &button : {revertChaptersButton, unrevertChaptersButton})
      button->superview().lock()->setAlpha(editing ? 0 : 1);
    if (download != editing) {
      auto config = editing
                        ? UIButtonConfiguration::filledButtonConfiguration()
                        : UIButtonConfiguration::tintedButtonConfiguration();
      const auto previous = downloadButton->configuration();
      config.setTitle(previous->title());
      config.setImage(previous->image());
      config.setButtonSize(previous->buttonSize());
      downloadButton->setConfiguration(config);
      download = editing;
    }
    setNeedsLayout();
  };
  if (!animated) {
    if (downloadButton->layer()->presentation()) {
      // Reuse during a transition must also retire the button's fill and ink.
      auto reset = [](auto &visit,
                      const std::shared_ptr<UIView> &view) -> void {
        view->layer()->removeAllAnimations();
        for (auto &child : view->subviews())
          visit(visit, child);
      };
      for (auto &child : contentView()->subviews())
        reset(reset, child);
    }
    UIView::performWithoutAnimation(update);
    return;
  }
  layoutIfNeeded();
  UIView::animate(
      .3, 0, UIViewAnimationOptions(beginFromCurrentState | curveEaseInOut),
      [&] {
        update();
        layoutIfNeeded();
      });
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
  const auto trailing = b.width() - m.right;
  const auto fit = downloadButton->sizeThatFits({10000, height});
  const auto x = download ? trailing - fit.width : m.left;
  downloadButton->setFrame(
      {x, (height - fit.height) / 2, fit.width, fit.height});

  // Edit slots collapse at the leading margin, sort slots at the trailing
  // margin. The flexible spacer switches sides around Download.
  auto place = [&](const std::shared_ptr<UIButton> &button, NXFloat edge,
                   bool rightAligned) {
    auto slot = button->superview().lock();
    const auto size = button->sizeThatFits({10000, height});
    const auto width = slot->alpha() == 0 ? 0.f : size.width;
    const auto left = rightAligned ? edge - width : edge;
    slot->setFrame({left, (height - size.height) / 2, width, size.height});
    button->setFrame({{}, size});
    return left;
  };
  place(downloadCancelButton, m.left, false);
  place(selectAllButton, download ? x - 8 : m.left, true);
  auto sort = place(unrevertChaptersButton, trailing, true);
  place(revertChaptersButton, download ? trailing : sort - 8, true);
}
} // namespace ReManga
