#include "BookmarksViewController.h"
#include "Screens/Catalog/Cells/MangaCell/MangaCell.h"
#include <cmath>

using namespace NXKit;
namespace ReManga {
class BookmarksViewController::Delegates : public UICollectionViewDelegateFlowLayout {
public:
  std::weak_ptr<BookmarksViewController> parent;
  NXSize collectionViewLayoutSizeForItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &collection,
      const std::shared_ptr<UICollectionViewLayout> &layout, IndexPath) override {
    const auto flow = std::static_pointer_cast<UICollectionViewFlowLayout>(layout);
    const auto margins = collection->layoutMargins();
    const NXFloat columns = collection->bounds().width() < 600 ? 3 : 5;
    const auto width = std::max(1.f, std::floor((collection->bounds().width() -
        margins.left - margins.right - (columns - 1) * flow->minimumInteritemSpacing()) / columns));
    return {width, width * 1.41f + 42};
  }
  void collectionViewDidSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    if (auto self = parent.lock())
      if (auto item = self->dataSource->itemIdentifierForIndexPath(path))
        self->viewModel->showDetails(*item);
  }
};

BookmarksViewController::BookmarksViewController(std::shared_ptr<BookmarksViewModel> vm,
                                                 std::shared_ptr<Services> service)
    : BaseViewController(std::move(vm)), services(std::move(service)) {
  setTitle(viewModel->title.value());
}
void BookmarksViewController::viewDidLoad() {
  flowLayout = std::make_shared<UICollectionViewFlowLayout>();
  flowLayout->setMinimumLineSpacing(10);
  flowLayout->setMinimumInteritemSpacing(systemMinimumLayoutMargins().left);
  flowLayout->setSectionInset({10, 0, 0, 0});
  flowLayout->setSectionInsetReference(UICollectionViewFlowLayoutSectionInsetReference::layoutMargins);
  collectionView = new_shared<UICollectionView>(NXRect{}, flowLayout);
  collectionView->setLayoutMargins(UIEdgeInsets::zero);
  collectionView->setPreservesSuperviewLayoutMargins(true);
  collectionView->setAlwaysBounceVertical(true);
  collectionView->setBackgroundColor(UIColor::systemBackground);
  collectionView->setVerticalScrollIndicatorInsets({44, 0, 0, 0});
  collectionView->setRemembersLastFocusedIndexPath(true);
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  collectionView->registerClass([service = services] {
    return new_shared<MangaCell>(service);
  }, "MangaCell");

  auto weak = weak_from_base<BookmarksViewController>();
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak;
  collectionView->delegate = delegates;
  dataSource = std::make_shared<DataSource>(collectionView,
      [](auto collection, IndexPath path, const auto &model) {
        auto cell = std::static_pointer_cast<MangaCell>(
            collection->dequeueReusableCellWithReuseIdentifier("MangaCell", path));
        cell->setup(model);
        return cell;
      });
  collectionView->dataSource = dataSource;
  filterButton = std::make_shared<UIBarButtonItem>();
  disposeBag.push_back(viewModel->items.bind([weak](const auto &models) {
    if (auto self = weak.lock())
      self->applyModels(models);
  }));
  auto update = [weak](const auto &) {
    if (auto self = weak.lock())
      self->setupFilterSelectionMenu();
  };
  disposeBag.push_back(viewModel->bookmarkTypes.bind(update));
  disposeBag.push_back(viewModel->selectedBookmarkType.bind(update));
  BaseViewController::viewDidLoad();
  viewModel->binding();
}
void BookmarksViewController::viewWillAppear(bool animated) {
  BaseViewController::viewWillAppear(animated);
  if (collectionView)
    for (const auto &path : collectionView->indexPathsForSelectedItems())
      collectionView->deselectItemAtIndexPath(path, animated);
  viewModel->reload();
}
void BookmarksViewController::viewDidLayoutSubviews() {
  collectionView->setFrame(view()->bounds());
  BaseViewController::viewDidLayoutSubviews();
}
void BookmarksViewController::viewLayoutMarginsDidChange() {
  BaseViewController::viewLayoutMarginsDidChange();
  if (flowLayout)
    flowLayout->setMinimumInteritemSpacing(systemMinimumLayoutMargins().left);
}
void BookmarksViewController::applyModels(const BookmarksViewModel::Items &models) {
  DataSource::Snapshot snapshot;
  snapshot.appendSections({0});
  snapshot.appendItems(models);
  dataSource->apply(std::move(snapshot));
}
void BookmarksViewController::setupFilterSelectionMenu() {
  const auto &selected = viewModel->selectedBookmarkType.value();
  const auto &types = viewModel->bookmarkTypes.value();
  UIMenu::Children actions;
  auto append = [&](const std::string &title, std::optional<ApiMangaBookmarkModel> type) {
    const bool checked = selected == type;
    auto action = std::make_shared<UIAction>(title, [weak = weak_from_base<BookmarksViewController>(),
                                                       type = std::move(type)] {
      if (auto self = weak.lock())
        self->viewModel->selectedBookmarkType.accept(type);
    });
    action->setState(checked ? UIMenuElementState::on : UIMenuElementState::off);
    actions.push_back(action);
  };
  append("Все", std::nullopt);
  for (const auto &type : types)
    append(type.name, type);
  filterButton->setImage(UIImage::systemImageNamed(selected
      ? "line.3.horizontal.decrease.circle.fill" : "line.3.horizontal.decrease.circle"));
  filterButton->setMenu(UIMenu::menuWithChildren(std::move(actions)));
  navigationItem()->setTrailingItemGroups(types.size() > 1
      ? std::vector{UIBarButtonItemGroup::fixedGroup({filterButton})}
      : std::vector<std::shared_ptr<UIBarButtonItemGroup>>{});
}
} // namespace ReManga
