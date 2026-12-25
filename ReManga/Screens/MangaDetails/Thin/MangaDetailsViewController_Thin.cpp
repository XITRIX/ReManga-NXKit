#include "MangaDetailsViewController_Thin.h"
#include "UIImageColors.h"
#include <UILayoutGuide.h>
using namespace NXKit;
namespace ReManga {
namespace {
constexpr NXFloat actionSize = 50;
constexpr NXFloat actionSpacing = 8;
}
class MangaDetailsViewController::BackgroundView : public UIView {
public:
  std::weak_ptr<MangaDetailsViewController> parent;
  void layoutSubviews() override {
    UIView::layoutSubviews();
    if (auto self = parent.lock())
      self->layoutBackground();
  }
};
class MangaDetailsViewController::Delegates : public UICollectionViewDelegate {
public:
  std::weak_ptr<MangaDetailsViewController> parent;
  void scrollViewDidScroll(std::shared_ptr<UIScrollView>) override {
    if (auto self = parent.lock())
      self->updateBackgroundImageSize();
  }
  bool canSelect(IndexPath path) const {
    if (const auto self = parent.lock())
      if (const auto vm = self->dataSource->itemIdentifierForIndexPath(path))
        return self->viewModel->shouldSelectModel(*vm);
    return false;
  }
  std::optional<bool> collectionViewCanFocusItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    return canSelect(path);
  }
  bool collectionViewShouldHighlightItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    return canSelect(path);
  }
  bool collectionViewShouldSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    return canSelect(path);
  }
  void collectionViewDidSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &c, IndexPath p) override {
    if (auto self = parent.lock()) {
      self->viewModel->selectedItems = c->indexPathsForSelectedItems();
      if (auto vm = self->dataSource->itemIdentifierForIndexPath(p))
        self->viewModel->itemSelected(*vm);
    }
  }
  void collectionViewDidDeselectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &c, IndexPath) override {
    if (auto self = parent.lock())
      self->viewModel->selectedItems = c->indexPathsForSelectedItems();
  }
};
MangaDetailsViewController::MangaDetailsViewController(
    std::shared_ptr<MangaDetailsViewModel> vm)
    : BaseViewController(std::move(vm)) {
  navigationItem()->setLargeTitleDisplayMode(
      UINavigationItemLargeTitleDisplayMode::never);
}
void MangaDetailsViewController::viewDidLoad() {
  auto weak = weak_from_base<MangaDetailsViewController>();
  if (auto p = parent().lock())
    p->setOverrideTraitCollection(
        UITraitCollection::traitCollectionWithUserInterfaceLevel(
            UIUserInterfaceLevel::elevated),
        shared_from_this());
  collectionView = new_shared<UICollectionView>(
      NXRect{}, std::make_shared<UICollectionViewFlowLayout>());
  collectionView->setPreservesSuperviewLayoutMargins(true);
  collectionView->setAlwaysBounceVertical(true);
  collectionView->setKeyboardDismissMode(UIScrollViewKeyboardDismissMode::interactive);
  collectionView->setAllowsMultipleSelectionDuringEditing(true);
  collectionView->setRemembersLastFocusedIndexPath(true);
  collectionView->setFocusTrackingMode(UIScrollViewFocusTrackingMode::natural);
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  imageViewHolder = new_shared<BackgroundView>();
  imageViewHolder->parent = weak;
  imageViewHolder->setPreservesSuperviewLayoutMargins(true);
  imageViewHolder->setUserInteractionEnabled(true);
  imageView = new_shared<UIImageView>();
  imageView->setContentMode(UIViewContentMode::scaleAspectFill);
  imageView->setClipsToBounds(true);
  imageView->setBackgroundColor(UIColor::secondarySystemGroupedBackground);
  imageViewHolder->addSubview(imageView);
  gradientView = new_shared<GradientView>();
  gradientView->startColor = UIColor::clear;
  gradientView->endColor = UIColor::black;
  gradientView->updateColors();
  gradientView->setPreservesSuperviewLayoutMargins(true);
  imageViewHolder->addSubview(gradientView);
  titleLabel = new_shared<UILabel>();
  titleLabel->setFont(UIFont::boldSystemFontOfSize(21));
  titleLabel->setOverrideUserInterfaceStyle(UIUserInterfaceStyle::dark);
  titleLabel->setNumberOfLines(0);
  gradientView->addSubview(titleLabel);
  subtitleLabel = new_shared<UILabel>();
  subtitleLabel->setFont(UIFont::systemFontOfSize(15));
  subtitleLabel->setOverrideUserInterfaceStyle(UIUserInterfaceStyle::dark);
  subtitleLabel->setTextColor(UIColor::secondaryLabel);
  subtitleLabel->setNumberOfLines(0);
  gradientView->addSubview(subtitleLabel);
  UIGlassContainerEffect glass;
  glass.setSpacing(actionSpacing);
  actionContainer = new_shared<GlassContainerView>(glass);
  gradientView->addSubview(actionContainer);
  auto configuration =
      UIButtonConfiguration::prominentGlassButtonConfiguration();
  configuration.setCornerStyle(UIButtonConfigurationCornerStyle::capsule);
  bookmarkButton = UIButton::buttonWithConfiguration(configuration);
  bookmarkButton->setShowsMenuAsPrimaryAction(true);
  bookmarkButton->setHidden(true);
  actionContainer->contentView()->addSubview(bookmarkButton);
  continueButton =
      UIButton::buttonWithConfiguration(configuration, UIAction("", [weak] {
                                          if (auto self = weak.lock())
                                            self->viewModel->continueReading();
                                        }));
  actionContainer->contentView()->addSubview(continueButton);
  continueButtonLoadingIndicator = new_shared<UIActivityIndicatorView>();
  continueButtonLoadingIndicator->setColor(UIColor::white);
  actionContainer->contentView()->addSubview(continueButtonLoadingIndicator);
  headerCapView = new_shared<UIView>();
  headerCapView->setClipsToBounds(true);
  headerCapView->setCornerConfiguration(
      UICornerConfiguration::uniformTopRadius(UICornerRadius::fixed(16)));
  imageViewHolder->addSubview(headerCapView);
  fluidGradientViewHolder = new_shared<UIView>();
  headerCapView->addSubview(fluidGradientViewHolder);
  activityIndicator =
      new_shared<UIActivityIndicatorView>(UIActivityIndicatorViewStyle::large);
  imageViewHolder->addSubview(activityIndicator);
  collectionView->setBackgroundView(imageViewHolder);
  dataSource = std::make_shared<MvvmCollectionViewDataSource>(collectionView);
  collectionView->dataSource = dataSource;
  collectionView->setCollectionViewLayout(
      std::make_shared<MvvmCollectionViewLayout>(dataSource));
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak;
  collectionView->delegate = delegates;
  navTitleLabel = new_shared<UILabel>();
  navTitleLabel->setFont(UIFont::systemFontOfSize(17, UIFontWeightSemibold));
  navTitleLabel->setTextAlignment(NSTextAlignment::center);
  navTitleLabel->setHidden(true);
  navigationItem()->setTitleView(navTitleLabel);
  disposeBag.push_back(viewModel->title.bind([weak](const auto &title) {
    if (auto self = weak.lock()) {
      self->titleLabel->setText(title);
      self->navTitleLabel->setText(title);
      self->setTitle(title);
      self->imageViewHolder->setNeedsLayout();
    }
  }));
  disposeBag.push_back(viewModel->detail.bind([weak](const auto &text) {
    if (auto self = weak.lock()) {
      self->subtitleLabel->setText(text);
      self->imageViewHolder->setNeedsLayout();
    }
  }));
  disposeBag.push_back(viewModel->items.bind([weak](const auto &sections) {
    if (auto self = weak.lock()) {
      self->dataSource->applyModels(sections);
      self->updateCollectionViewInset();
    }
  }));
  disposeBag.push_back(
      viewModel->chaptersMenuVM->downloadState.bind([weak](bool editing) {
        if (auto self = weak.lock())
          self->collectionView->setEditing(editing);
      }));
  disposeBag.push_back(viewModel->isChaptersFetchingDone.bind([weak](
                                                                  bool done) {
    if (auto self = weak.lock()) {
      auto config = *self->continueButton->configuration();
      config.setImage(done ? UIImage::systemImageNamed("play.fill") : nullptr);
      self->continueButton->setConfiguration(config);
      if (done)
        self->continueButtonLoadingIndicator->stopAnimating();
      else
        self->continueButtonLoadingIndicator->startAnimating();
    }
  }));
  disposeBag.push_back(viewModel->image.bind([weak](const auto &path) {
    if (auto self = weak.lock(); self && !path.empty()) {
      self->activityIndicator->startAnimating();
      const auto ticket = ++self->imageGeneration;
      self->viewModel->services->image(path, [weak, ticket](auto result) {
        if (auto self = weak.lock(); self && ticket == self->imageGeneration) {
          self->activityIndicator->stopAnimating();
          if (result) {
            self->imageView->setImage(result.value);
            self->viewModel->services->imageColors(result.value, [weak, ticket](auto palette) {
              if (auto self = weak.lock(); self && ticket == self->imageGeneration)
                self->updateGradientBlobsView(palette);
            });
          }
        }
      });
    }
  }));
  const auto applyBookmarks = [weak](const auto &) {
    if (auto self = weak.lock())
      self->applyBookmarksMenu();
  };
  disposeBag.push_back(viewModel->bookmarks.bind(applyBookmarks));
  disposeBag.push_back(viewModel->currentBookmark.bind(applyBookmarks));
  viewModel->showBookmarkError = [weak](std::string error) {
    if (auto self = weak.lock(); self && self->view()->window()) {
      auto alert = UIAlertController::alertControllerWithTitle("Ошибка", std::move(error));
      alert->addAction(std::make_shared<UIAlertAction>("ОК", UIAlertActionStyle::cancel));
      self->present(alert, true);
    }
  };
  viewModel->selectAll = [weak] {
    if (auto self = weak.lock()) {
      auto sections = self->dataSource->snapshot().sectionIdentifiers();
      for (size_t s = 0; s < sections.size(); ++s)
        for (size_t i = 0; i < sections[s]->items.size(); ++i)
          if (self->viewModel->shouldSelectModel(sections[s]->items[i]))
            self->collectionView->selectItemAtIndexPath({int(i), int(s)});
      self->viewModel->selectedItems =
          self->collectionView->indexPathsForSelectedItems();
    }
  };
  BaseViewController::viewDidLoad();
  viewModel->binding();
}
void MangaDetailsViewController::applyBookmarksMenu() {
  const auto current = viewModel->currentBookmark.value();
  UIMenu::Children actions;
  for (const auto &type : viewModel->bookmarks.value()) {
    auto action = std::make_shared<UIAction>(type.name, [weak = weak_from_base<MangaDetailsViewController>(), type] {
      if (auto self = weak.lock())
        self->viewModel->selectBookmark(type);
    });
    action->setState(type.id == current ? UIMenuElementState::on : UIMenuElementState::off);
    actions.push_back(action);
  }
  bookmarkButton->setHidden(actions.empty());
  bookmarkButton->setMenu(UIMenu::menuWithChildren(std::move(actions)));
  auto configuration = *bookmarkButton->configuration();
  configuration.setImage(UIImage::systemImageNamed(current.empty() ? "bookmark" : "bookmark.fill"));
  bookmarkButton->setConfiguration(configuration);
  view()->setNeedsLayout();
}
void MangaDetailsViewController::viewDidLayoutSubviews() {
  collectionView->setFrame(view()->bounds());
  updateCollectionViewInset();
  updateBackgroundImageSize();
  BaseViewController::viewDidLayoutSubviews();
}
void MangaDetailsViewController::viewWillAppear(bool animated) {
  BaseViewController::viewWillAppear(animated);
  if (dataSource)
    dataSource->deselectItems();
}
NXFloat MangaDetailsViewController::contentOffset() const {
  return std::min(collectionView->bounds().width() * 1.41f,
                  collectionView->layoutMarginsGuide()->layoutFrame().height() *
                      3 / 4);
}
void MangaDetailsViewController::updateCollectionViewInset() {
  const auto height = std::max(0.f, contentOffset());
  if (viewModel->insetVM->height.value() != height)
    viewModel->insetVM->height.accept(height);
}
void MangaDetailsViewController::updateBackgroundImageSize() {
  if (!imageViewHolder)
    return;
  imageViewHolder->setNeedsLayout();
  const auto alpha = std::clamp(
      (collectionView->contentOffset().y + collectionView->contentInset().top) /
          8,
      0.f, 1.f);
  navTitleLabel->setHidden(alpha <= 0);
  navTitleLabel->setAlpha(alpha);
  if (collectionView->contentOffset().y + collectionView->bounds().height() >
      collectionView->contentSize().height - 400)
    viewModel->bottomReached();
}
void MangaDetailsViewController::layoutBackground() {
  if (!imageView)
    return;
  const auto b = imageViewHolder->bounds();
  const auto h =
      std::max(0.f, -collectionView->contentOffset().y + contentOffset());
  imageView->setFrame({0, 0, b.width(), h});
  activityIndicator->setFrame({(b.width() - 37) / 2, (h - 37) / 2, 37, 37});
  const auto margins = collectionView->layoutMargins();
  const auto playX =
      bookmarkButton->isHidden() ? 0.f : actionSize + actionSpacing;
  const auto actionsWidth = playX + actionSize;
  const auto textWidth = std::max(0.f, b.width() - margins.left - margins.right -
                                          actionsWidth - actionSpacing);
  const auto titleHeight = titleLabel->sizeThatFits({textWidth, 10000}).height;
  const auto subtitleHeight =
      subtitleLabel->sizeThatFits({textWidth, 10000}).height;
  const auto stackHeight = std::max(actionSize, titleHeight + subtitleHeight);
  const auto gradientHeight = 88 + stackHeight + 12 + 16;
  gradientView->setFrame({0, h - gradientHeight, b.width(), gradientHeight});
  const auto textY = 88 + stackHeight - titleHeight - subtitleHeight;
  titleLabel->setFrame({margins.left, textY, textWidth, titleHeight});
  subtitleLabel->setFrame(
      {margins.left, textY + titleHeight, textWidth, subtitleHeight});
  actionContainer->setFrame({b.width() - margins.right - actionsWidth,
                             88 + stackHeight - actionSize, actionsWidth,
                             actionSize});
  bookmarkButton->setFrame({0, 0, actionSize, actionSize});
  continueButton->setFrame({playX, 0, actionSize, actionSize});
  constexpr NXFloat spinnerSize = 20;
  constexpr auto inset = (actionSize - spinnerSize) / 2;
  continueButtonLoadingIndicator->setFrame(
      {playX + inset, inset, spinnerSize, spinnerSize});
  headerCapView->setFrame(
      {0, h - 16, b.width(), std::max(0.f, b.height() - h + 16)});
  fluidGradientViewHolder->setFrame(headerCapView->bounds());
  if (fluidGradientView)
    fluidGradientView->view()->setFrame(fluidGradientViewHolder->bounds());
}
void MangaDetailsViewController::updateGradientBlobsView(
    const std::optional<UIImageColors> &colors) {
  if (fluidGradientView) {
    fluidGradientView->willMoveToParent(nullptr);
    fluidGradientView->view()->removeFromSuperview();
    fluidGradientView->removeFromParent();
    fluidGradientView = nullptr;
  }
  if (!colors)
    return;
  fluidGradientView = new_shared<UIFluidGradientView>(
      std::vector{colors->background, colors->primary},
      std::vector{colors->secondary, colors->detail}, .3, 1);
  addChild(fluidGradientView);
  fluidGradientViewHolder->addSubview(fluidGradientView->view());
  fluidGradientView->view()->setFrame(fluidGradientViewHolder->bounds());
  fluidGradientView->didMoveToParent(shared_from_this());
}
} // namespace ReManga
