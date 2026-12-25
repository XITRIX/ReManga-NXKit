#include "MangaReaderViewController.h"
#include "Cells/MangaReaderPageCell/MangaReaderPageCell.h"
#include "Screens/MangaDetails/MangaDetailsViewModel.h"
#include "Screens/Overlays/MangaPayment/MangaPaymentViewController.h"
#include "Utils/Properties.h"
#include <UILayoutGuide.h>
#include <algorithm>
using namespace NXKit;
namespace ReManga {
MangaReaderHeaderView::MangaReaderHeaderView() {
  UIGlassEffect effect;
  effect.setInteractive(true);
  navBarViewBackground = new_shared<BackdropEffectView>(effect);
  navBarViewBackground->setCornerConfiguration(
      UICornerConfiguration::capsule());
  addSubview(navBarViewBackground);
  auto make = [](std::string image) {
    auto c = UIButtonConfiguration::plainButtonConfiguration();
    c.setButtonSize(UIButtonConfigurationSize::mini);
    c.setImage(image.empty() ? nullptr : UIImage::systemImageNamed(image));
    c.setIndicator(UIButtonConfigurationIndicator::none);
    c.setPreferredSymbolConfigurationForImage(
        UIImageSymbolConfiguration::configurationWithWeight(
            UIImageSymbolWeight::semibold));
    return UIButton::buttonWithConfiguration(c, UIAction("", [] {}));
  };
  previousButton = make("chevron.left");
  nextButton = make("chevron.right");
  // Original XIB: unconfigured custom button, system17 semibold title label.
  headerTitleButton = UIButton::buttonWithType(UIButtonType::custom);
  headerTitleButton->titleLabel()->setFont(
      UIFont::systemFontOfSize(17, UIFontWeightSemibold));
  headerTitleButton->setTintColor(UIColor::label);
  headerTitleButton->setShowsMenuAsPrimaryAction(true);
  for (auto b : {previousButton, headerTitleButton, nextButton})
    navBarViewBackground->addSubview(b);
}
NXSize MangaReaderHeaderView::sizeThatFits(NXSize s) {
  NXFloat width = 0, height = 0;
  for (auto b : {previousButton, headerTitleButton, nextButton}) {
    auto size = b->sizeThatFits(s);
    width += size.width;
    height = std::max(height, size.height);
  }
  return {width + 48, height + 16};
}
void MangaReaderHeaderView::layoutSubviews() {
  UIView::layoutSubviews();
  navBarViewBackground->setFrame(
      {8, 0, std::max(0.f, bounds().width() - 16), bounds().height()});
  const auto b = navBarViewBackground->bounds();
  const auto p = previousButton->sizeThatFits(b.size),
             n = nextButton->sizeThatFits(b.size);
  // Split the whole pill into contiguous targets, including the padding
  // around each chevron. Keep the chapter title usable at narrow widths.
  const auto side = std::min(std::max({44.f, p.width + 12, n.width + 12}),
                             b.width() / 3);
  previousButton->setFrame({0, 0, side, b.height()});
  headerTitleButton->setFrame({side, 0, b.width() - 2 * side, b.height()});
  nextButton->setFrame({b.width() - side, 0, side, b.height()});
}
class MangaReaderViewController::Delegates
    : public UICollectionViewDelegateFlowLayout,
      public UINavigationBarDelegate,
      public UIToolbarDelegate,
      public UIGestureRecognizerDelegate {
public:
  std::weak_ptr<MangaReaderViewController> parent;
  NXSize collectionViewLayoutSizeForItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &c,
      const std::shared_ptr<UICollectionViewLayout> &, IndexPath p) override {
    auto self = parent.lock();
    if (!self || p.item() < 0 ||
        size_t(p.item()) >= self->viewModel->pages.value().size())
      return {};
    const auto vm = self->viewModel->pages.value()[p.item()];
    const auto inset = self->pageLayout->sectionInset();
    const auto traits = c->traitCollection();
    const auto scale = traits ? std::max(1.f, traits->displayScale()) : 1.f;
    const auto width =
        std::max(1.f / scale, c->bounds().width() - inset.left - inset.right);
    if (auto page = std::dynamic_pointer_cast<MangaReaderPageViewModel>(vm)) {
      const auto image = page->imageSize.value();
      return {width, readerPageHeight(width, image.width, image.height, scale)};
    }
    return {width, 50};
  }
  void scrollViewDidScroll(std::shared_ptr<UIScrollView> scroll) override {
    if (auto self = parent.lock()) {
      self->setNavigationVisibility(scroll);
      auto paths = self->collectionView->indexPathsForVisibleItems();
      std::sort(paths.begin(), paths.end(),
                [](auto a, auto b) { return a.item() < b.item(); });
      if (!paths.empty()) {
        const auto index = size_t(paths.front().item());
        if (index != self->lastPage &&
            index + 1 < self->viewModel->pages.value().size()) {
          self->lastPage = index;
          self->viewModel->rememberPage(index);
        }
      }
    }
  }
  bool gestureRecognizerShouldRecognizeSimultaneouslyWith(
      std::shared_ptr<UIGestureRecognizer> first,
      std::shared_ptr<UIGestureRecognizer> second) override {
    if (auto self = parent.lock())
      return (first == self->pinchGesture &&
              second == self->collectionView->panGestureRecognizer()) ||
             (second == self->pinchGesture &&
              first == self->collectionView->panGestureRecognizer());
    return false;
  }
  UIBarPosition positionForBar(const std::shared_ptr<UIView> &bar) override {
    if (auto self = parent.lock())
      return bar == self->navigationBar ? UIBarPosition::topAttached
                                        : UIBarPosition::bottom;
    return UIBarPosition::any;
  }
};
MangaReaderViewController::MangaReaderViewController(
    std::shared_ptr<MangaReaderViewModel> vm)
    : BaseViewController(std::move(vm)) {
  setModalPresentationStyle(UIModalPresentationStyle::fullScreen);
}
void MangaReaderViewController::viewDidLoad() {
  auto weak = weak_from_base<MangaReaderViewController>();
  setViewRespectsSystemMinimumLayoutMargins(false);
  view()->setLayoutMargins({0, 0, 0, 0});
  pageLayout = std::make_shared<UICollectionViewFlowLayout>();
  pageLayout->setMinimumLineSpacing(0);
  pageLayout->setMinimumInteritemSpacing(0);
  collectionView = new_shared<UICollectionView>(NXRect{}, pageLayout);
  collectionView->setLayoutMargins({0, 0, 0, 0});
  collectionView->setAlwaysBounceVertical(true);
  collectionView->setAllowsFocus(false);
  view()->addSubview(collectionView);
  dataSource = std::make_shared<MvvmCollectionViewDataSource>(collectionView);
  collectionView->dataSource = dataSource;
  navigationBar = new_shared<UINavigationBar>();
  navigationBar->setPrefersLargeTitles(false);
  toolBar = new_shared<UIToolbar>();
  view()->addSubview(navigationBar);
  view()->addSubview(toolBar);
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak;
  collectionView->delegate = delegates;
  navigationBar->setDelegate(delegates);
  toolBar->setDelegate(delegates);
  navHeaderView = new_shared<MangaReaderHeaderView>();
  navigationItem()->setTitleView(navHeaderView);
  navigationItem()->setLargeTitleDisplayMode(
      UINavigationItemLargeTitleDisplayMode::never);
  auto dismiss = std::make_shared<UIBarButtonItem>(
      UIBarButtonSystemItem::close, UIAction("", [weak] {
        if (auto self = weak.lock())
          self->dismiss(true);
      }));
  dismiss->setStyle(UIBarButtonItemStyle::done);
  navigationItem()->setTrailingItemGroups(
      {UIBarButtonItemGroup::fixedGroup({dismiss})});
  navigationBar->setItems({navigationItem()});
  navHeaderView->previousButton->addAction(
      UIAction("",
               [weak] {
                 if (auto self = weak.lock())
                   self->viewModel->gotoPreviousChapter();
               }),
      UIControlEvent::primaryActionTriggered);
  navHeaderView->nextButton->addAction(
      UIAction("",
               [weak] {
                 if (auto self = weak.lock())
                   self->viewModel->gotoNextChapter();
               }),
      UIControlEvent::primaryActionTriggered);
  auto make = [](std::string image) {
    auto c = UIButtonConfiguration::plainButtonConfiguration();
    c.setImage(image.empty() ? nullptr : UIImage::systemImageNamed(image));
    c.setIndicator(UIButtonConfigurationIndicator::none);
    return UIButton::buttonWithConfiguration(c);
  };
  likeButton = make("heart");
  commentsButton = make("");
  bookmarkButton = make("bookmark");
  bookmarkButton->setShowsMenuAsPrimaryAction(true);
  likeButtonItem = std::make_shared<UIBarButtonItem>(likeButton);
  bookmarkButtonItem = std::make_shared<UIBarButtonItem>(bookmarkButton);
  toolBar->setItems(
      {likeButtonItem,
       std::make_shared<UIBarButtonItem>(UIBarButtonSystemItem::flexibleSpace),
       std::make_shared<UIBarButtonItem>(commentsButton),
       UIBarButtonItem::fixedSpaceItemOfWidth(16), bookmarkButtonItem});
  toolBar->setHidden(viewModel->offline);
  viewModel->showActionError = [weak](std::string error) {
    if (auto self = weak.lock(); self && self->view()->window()) {
      auto alert = UIAlertController::alertControllerWithTitle("Ошибка", std::move(error));
      alert->addAction(std::make_shared<UIAlertAction>("ОК", UIAlertActionStyle::cancel));
      self->present(alert, true);
    }
  };
  likeButton->addAction(UIAction("", [weak] {
    if (auto self = weak.lock())
      self->viewModel->toggleLike();
  }), UIControlEvent::primaryActionTriggered);
  if (auto title = viewModel->titleVM; title && !viewModel->offline) {
    auto update = [weak](const auto &) {
      if (auto self = weak.lock())
        self->applyBookmarksMenu();
    };
    disposeBag.push_back(title->bookmarks.bind(update, false));
    disposeBag.push_back(title->currentBookmark.bind(update));
    disposeBag.push_back(Properties::shared().tintColor.bind(update, false));
  }
  commentsButton->addAction(UIAction("",
                                     [weak] {
                                       if (auto self = weak.lock();
                                           self &&
                                           self->viewModel->showComments)
                                         self->viewModel->showComments();
                                     }),
                            UIControlEvent::primaryActionTriggered);
  auto tap = new_shared<UITapGestureRecognizer>();
  tap->onStateChanged = [weak](auto gesture) {
    if (gesture->state() == UIGestureRecognizerState::ended)
      if (auto self = weak.lock())
        self->toggleBarsHidden();
  };
  collectionView->addGestureRecognizer(tap);
  pinchGesture = new_shared<UIPinchGestureRecognizer>();
  pinchGesture->delegate = delegates;
  pinchGesture->onStateChanged = [weak](auto) {
    if (auto self = weak.lock())
      self->zoomReader();
  };
  collectionView->addGestureRecognizer(pinchGesture);
  viewModel->dismiss = [weak] {
    if (auto self = weak.lock())
      self->dismiss(true);
  };
  disposeBag.push_back(viewModel->pages.bind([weak](const auto &models) {
    if (auto self = weak.lock())
      self->applyModels(models);
  }));
  disposeBag.push_back(
      viewModel->previousActionAvailable.bind([weak](bool value) {
        if (auto self = weak.lock())
          self->navHeaderView->previousButton->setEnabled(value);
      }));
  disposeBag.push_back(viewModel->nextActionAvailable.bind([weak](bool value) {
    if (auto self = weak.lock())
      self->navHeaderView->nextButton->setEnabled(value);
  }));
  disposeBag.push_back(viewModel->chapterName.bind([weak](const auto &text) {
    if (auto self = weak.lock()) {
      self->navHeaderView->headerTitleButton->setTitle(text,
                                                       UIControlState::normal);
      self->navigationBar->setNeedsLayout();
      self->applyMenu();
    }
  }));
  disposeBag.push_back(viewModel->chapterLike.bind([weak](const auto &state) {
    if (auto self = weak.lock()) {
      const auto [liked, count] = state;
      auto item = self->likeButtonItem;
      item->setStyle(liked ? UIBarButtonItemStyle::done : UIBarButtonItemStyle::plain);
      const auto tint = liked ? std::optional{UIColor::systemPink.withAlphaComponent(.3f)}
                              : std::nullopt;
      if (item->tintColor() != tint)
        item->setTintColor(tint);
      auto l = *self->likeButton->configuration();
      l.setImage(UIImage::systemImageNamed(liked ? "heart.fill" : "heart"));
      l.setTitle(" " + std::to_string(count));
      self->likeButton->setConfiguration(l);
      self->toolBar->setNeedsLayout();
    }
  }, false));
  disposeBag.push_back(viewModel->commentsCount.bind([weak](int value) {
    if (auto self = weak.lock()) {
      auto c = *self->commentsButton->configuration();
      c.setTitle("Коментарии " + std::to_string(value));
      self->commentsButton->setConfiguration(c);
      self->toolBar->setNeedsLayout();
    }
  }));
  BaseViewController::viewDidLoad();
  view()->setBackgroundColor(UIColor::black);
  viewModel->binding();
}
void MangaReaderViewController::applyBookmarksMenu() {
  const auto &title = viewModel->titleVM;
  const auto &current = title->currentBookmark.value();
  UIMenu::Children actions;
  for (const auto &group : title->bookmarks.value()) {
    auto action = std::make_shared<UIAction>(
        group.name, [weak = weak_from_base<MangaReaderViewController>(), group] {
          if (auto self = weak.lock())
            self->viewModel->selectBookmark(group);
        });
    action->setState(group.id == current ? UIMenuElementState::on : UIMenuElementState::off);
    actions.push_back(action);
  }
  bookmarkButton->setEnabled(!actions.empty());
  bookmarkButton->setMenu(UIMenu::menuWithChildren(std::move(actions)));
  const auto tint = current.empty() ? std::nullopt
                                   : std::optional{Properties::shared().tintColor.value()};
  if (bookmarkButtonItem->tintColor() != tint)
    bookmarkButtonItem->setTintColor(tint);
  auto configuration = *bookmarkButton->configuration();
  configuration.setImage(UIImage::systemImageNamed(current.empty() ? "bookmark" : "bookmark.fill"));
  bookmarkButton->setConfiguration(configuration);
  toolBar->setNeedsLayout();
}
void MangaReaderViewController::viewDidLayoutSubviews() {
  const auto b = view()->bounds();
  const auto safe = view()->safeAreaInsets();
  if (zoomStartLocation && collectionView->bounds().size != b.size)
    resetZoom(false);
  collectionView->setFrame(b);
  // Keep the scroll surface full-screen, with one column for sizing and drawing.
  const auto traits = traitCollection();
  const auto column = traits && traits->horizontalSizeClass() ==
                                    UIUserInterfaceSizeClass::regular
                          ? view()->readableContentGuide()
                          : view()->safeAreaLayoutGuide();
  const auto frame = column->layoutFrame();
  const UIEdgeInsets insets{0, std::max(0.f, frame.minX() - b.minX()),
                            0, std::max(0.f, b.maxX() - frame.maxX())};
  if (pageLayout->sectionInset() != insets)
    pageLayout->setSectionInset(insets);
  const auto navHeight =
                 navigationBar->sizeThatFits({b.width(), b.height()}).height,
             toolHeight = toolBar->sizeThatFits({b.width(), b.height()}).height;
  navigationBar->setFrame(
      {0, barsHidden ? -navHeight : safe.top, b.width(), navHeight});
  toolBar->setFrame({0,
                     barsHidden || viewModel->offline
                         ? b.height()
                         : b.height() - safe.bottom - toolHeight,
                     b.width(), toolHeight});
  collectionView->setContentInset({navHeight, 0, toolHeight, 0});
  auto indicatorInsets = collectionView->verticalScrollIndicatorInsets();
  indicatorInsets.top = navHeight;
  indicatorInsets.bottom = toolHeight;
  collectionView->setVerticalScrollIndicatorInsets(indicatorInsets);
  BaseViewController::viewDidLayoutSubviews();
}
void MangaReaderViewController::stateDidChange(const ViewModelState &state) {
  if (state.code != ViewModelState::ErrorCode::needPayment) {
    BaseViewController::stateDidChange(state);
    return;
  }
  if (overlayViewController) {
    overlayViewController->willMoveToParent(nullptr);
    overlayViewController->view()->removeFromSuperview();
    overlayViewController->removeFromParent();
  }
  const auto index = viewModel->currentChapter.value();
  auto purchased = [weak = std::weak_ptr<MangaReaderViewModel>(viewModel), index,
                    notify = viewModel->chapterPurchased,
                    id = viewModel->chapters[index].id] {
    if (notify)
      notify(id);
    if (auto reader = weak.lock()) {
      reader->chapters[index].isAvailable = true;
      if (reader->currentChapter.value() == index)
        reader->loadPages();
    }
  };
  overlayViewController = new_shared<MangaPaymentViewController>(
      std::make_shared<MangaPaymentViewModel>(
          viewModel->chapters[index], viewModel->services, std::move(purchased)));
  attachOverlayViewController(overlayViewController);
}
void MangaReaderViewController::attachOverlayViewController(
    const std::shared_ptr<UIViewController> &c) {
  addChild(c);
  c->view()->setFrame(view()->bounds());
  view()->insertSubviewBelow(c->view(), navigationBar);
  c->didMoveToParent(shared_from_this());
}
void MangaReaderViewController::applyModels(
    const std::vector<std::shared_ptr<MvvmViewModel>> &models) {
  resetZoom(false);
  dataSource->registerModels(models);
  MvvmCollectionViewDataSource::Snapshot snapshot;
  auto section = std::make_shared<MvvmCollectionSectionModel>();
  section->id = "Pages";
  section->items = models;
  snapshot.appendSections({section});
  snapshot.appendItems(models, section);
  dataSource->apply(snapshot, false);
  lastPage = SIZE_MAX;
  collectionView->setContentOffset(
      {0, -collectionView->adjustedContentInset().top}, false);
  collectionView->layoutIfNeeded();
  if (!models.empty() && viewModel->resumePage) {
    auto index = std::min(viewModel->resumePage, models.size() - 1);
    if (auto attr = collectionView->collectionViewLayout()
                        ->layoutAttributesForItemAtIndexPath({int(index), 0}))
      collectionView->setContentOffset(
          {0, attr->frame.minY() - collectionView->adjustedContentInset().top},
          false);
    viewModel->resumePage = 0;
  }
  applyMenu();
}
void MangaReaderViewController::applyMenu() {
  std::vector<std::shared_ptr<UIMenuElement>> actions;
  for (size_t i = 0; i < viewModel->chapters.size(); ++i) {
    const auto &c = viewModel->chapters[i];
    auto action = std::make_shared<UIAction>(
        "Том " + c.tome + " Глава " + c.number + (c.isReaded ? "" : " •"),
        [weak = weak_from_base<MangaReaderViewController>(), i] {
          if (auto self = weak.lock()) {
            self->viewModel->resumePage = 0;
            self->viewModel->currentChapter.accept(int(i));
          }
        });
    action->setState(int(i) == viewModel->currentChapter.value()
                         ? UIMenuElementState::on
                         : UIMenuElementState::off);
    actions.push_back(action);
  }
  navHeaderView->headerTitleButton->setMenu(std::make_shared<UIMenu>(
      "", std::move(actions), UIMenuOptions::singleSelection));
}
bool MangaReaderViewController::couldHideNavigation() const {
  const auto offset = collectionView->contentOffset().y,
             max = collectionView->contentSize().height -
                   collectionView->bounds().height();
  return offset > 0 && max - offset > 0;
}
void MangaReaderViewController::setBarsHidden(bool hidden) {
  if (barsHidden == hidden)
    return;
  barsHidden = hidden;
  UIView::animate(
      .3, 0,
      UIViewAnimationOptions(beginFromCurrentState | allowUserInteraction),
      [weak = weak_from_base<MangaReaderViewController>()] {
        if (auto self = weak.lock()) {
          self->view()->setNeedsLayout();
          self->view()->layoutIfNeeded();
        }
      },
      [](bool) {});
}
void MangaReaderViewController::toggleBarsHidden() {
  if (!zoomStartLocation && couldHideNavigation())
    setBarsHidden(!barsHidden);
}
void MangaReaderViewController::setNavigationVisibility(
    const std::shared_ptr<UIScrollView> &s) {
  if (zoomStartLocation)
    return;
  if (const auto owner = view()->window(); owner && owner->currentUserInputType() == UIWindowInputType::focus) {
    setBarsHidden(false);
    return;
  }
  const auto velocity = s->panGestureRecognizer()->velocityIn(view()).y;
  if (!couldHideNavigation() || velocity > 500)
    setBarsHidden(false);
  else if (velocity < -500)
    setBarsHidden(true);
}
void MangaReaderViewController::resetZoom(bool animated) {
  zoomStartLocation.reset();
  collectionView->setScrollEnabled(true);
  auto reset = [weak = weak_from_base<MangaReaderViewController>()] {
    if (auto self = weak.lock())
      self->collectionView->setTransform(NXAffineTransform::identity);
  };
  if (animated)
    UIView::animate(
        .3, 0,
        UIViewAnimationOptions(beginFromCurrentState | allowUserInteraction),
        reset, [](bool) {});
  else
    reset();
}
void MangaReaderViewController::zoomReader() {
  const auto state = pinchGesture->state();
  if (state == UIGestureRecognizerState::began) {
    collectionView->setTransform(NXAffineTransform::identity);
    zoomStartLocation = pinchGesture->locationInView(view());
    collectionView->setScrollEnabled(false);
  }
  if (state == UIGestureRecognizerState::began ||
      state == UIGestureRecognizerState::changed) {
    if (!zoomStartLocation || pinchGesture->numberOfTouches() < 2)
      return;
    const auto location = pinchGesture->locationInView(view());
    const auto scale = std::clamp(pinchGesture->scale(), 1.f, 3.f);
    const auto center = collectionView->center();
    const auto focal = *zoomStartLocation - center;
    const auto translation =
        location - *zoomStartLocation + focal * (1 - scale);
    const auto maxX = collectionView->bounds().width() * (scale - 1) / 2,
               maxY = collectionView->bounds().height() * (scale - 1) / 2;
    collectionView->setTransform(NXAffineTransform{
        scale, 0, 0, scale, std::clamp(translation.x, -maxX, maxX),
        std::clamp(translation.y, -maxY, maxY)});
  } else if (state == UIGestureRecognizerState::ended ||
             state == UIGestureRecognizerState::cancelled ||
             state == UIGestureRecognizerState::failed)
    resetZoom(true);
}
} // namespace ReManga
