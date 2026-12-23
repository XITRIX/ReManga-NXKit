#include "CatalogViewController.h"
#include "Cells/MangaCell/MangaCell.h"
#include <cmath>
#include <unordered_set>
using namespace NXKit;
namespace ReManga {
class CatalogViewController::DataSource final
    : public UICollectionViewDiffableDataSource<int, std::shared_ptr<MangaCellViewModel>> {
public:
  using UICollectionViewDiffableDataSource::UICollectionViewDiffableDataSource;

  void update(const std::shared_ptr<UICollectionView> &collection,
              const CatalogViewModel::Models &models) {
    std::unordered_set<std::string> ids;
    CatalogViewModel::Models unique;
    unique.reserve(models.size());
    for (const auto &model : models)
      if (ids.insert(model->id.value()).second)
        unique.push_back(model);

    const auto count = collectionViewNumberOfItemsInSection(collection, 0);
    // Keep mounted cells only if their exact models and indices survive.
    if (count > 0 && unique.size() >= size_t(count)) {
      int i = 0;
      while (i < count && itemIdentifierForIndexPath({i, 0}) == unique[i])
        ++i;
      if (i == count) {
        if (unique.size() > size_t(count))
          appendItemsToLastSection({unique.begin() + count, unique.end()});
        return;
      }
    }
    Snapshot snapshot;
    snapshot.appendSections({0});
    snapshot.appendItems(unique);
    apply(std::move(snapshot));
  }
};

class CatalogViewController::Delegates
    : public UICollectionViewDelegateFlowLayout,
      public UISearchControllerDelegate,
      public UISearchResultsUpdating {
public:
  std::weak_ptr<CatalogViewController> parent;
  size_t searchToken = 0;
  NXSize collectionViewLayoutSizeForItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &collection,
      const std::shared_ptr<UICollectionViewLayout> &layout,
      IndexPath) override {
    auto flow = std::dynamic_pointer_cast<UICollectionViewFlowLayout>(layout);
    const NXFloat columns = collection->bounds().width() < 600 ? 3 : 5;
    const auto margins = collection->layoutMargins();
    const auto usableWidth =
        collection->bounds().width() - margins.left - margins.right;
    const auto width = std::max(
        1.f, std::floor((usableWidth -
                         (columns - 1) * flow->minimumInteritemSpacing()) /
                        columns));
    return {width, width * 1.41f + 42};
  }
  void scrollViewDidScroll(std::shared_ptr<UIScrollView> scroll) override {
    // Fetch the next page as it enters the collection's one-screen
    // lookahead so covers can start loading before the last row is visible.
    const auto height = scroll->bounds().height();
    const auto remaining = scroll->contentSize().height - scroll->contentOffset().y - height;
    if (height > 0 && remaining < height)
      if (auto self = parent.lock())
        self->viewModel->loadNext();
  }
  void collectionViewDidSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    if (auto self = parent.lock()) {
      if (auto item = self->dataSource->itemIdentifierForIndexPath(path))
        self->viewModel->showDetails(*item);
      self->searchController->searchBar()->endEditing(true);
    }
  }
  void willDismissSearchController(
      const std::shared_ptr<UISearchController> &) override {
    ++searchToken;
    if (auto self = parent.lock();
        self && !self->viewModel->searchQuery.value().empty())
      self->viewModel->searchQuery.accept("");
  }
  void updateSearchResultsForSearchController(
      const std::shared_ptr<UISearchController> &search) override {
    // Rx throttle(.seconds(1), latest:true): first value immediately, then the
    // latest text once per interval. No resetting the catalog on search edits.
    pendingText = search->searchBar()->text();
    if (searchScheduled)
      return;
    if (auto self = parent.lock())
      self->viewModel->searchQuery.accept(pendingText);
    searchScheduled = true;
    const auto token = searchToken;
    auto weak = parent;
    DispatchQueue::main()->asyncAfter(1, [weak, token] {
      if (auto self = weak.lock()) {
        auto d = self->delegates;
        d->searchScheduled = false;
        if (d->searchToken == token &&
            self->viewModel->searchQuery.value() != d->pendingText)
          self->viewModel->searchQuery.accept(d->pendingText);
      }
    });
  }

private:
  std::string pendingText;
  bool searchScheduled = false;
};
CatalogViewController::CatalogViewController(
    std::shared_ptr<CatalogViewModel> vm, std::shared_ptr<Services> s)
    : BaseViewController(std::move(vm)), services(std::move(s)) {
  setTitle(viewModel->title.value());
}
void CatalogViewController::viewDidLoad() {
  // Install XIB-equivalent hierarchy before the base class's overlay binding.
  auto flow = std::make_shared<UICollectionViewFlowLayout>();
  flow->setMinimumLineSpacing(10);
  flow->setSectionInsetReference(
      UICollectionViewFlowLayoutSectionInsetReference::layoutMargins);
  flow->setMinimumInteritemSpacing(systemMinimumLayoutMargins().left);
  collectionView = new_shared<UICollectionView>(NXRect{}, flow);
  collectionView->setAlwaysBounceVertical(true);
  collectionView->setPreservesSuperviewLayoutMargins(true);
  collectionView->setBackgroundColor(UIColor::systemBackground);
  collectionView->setRemembersLastFocusedIndexPath(true);
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  collectionView->registerClass(
      [s = services] { return new_shared<MangaCell>(s); }, "MangaCell");
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak_from_base<CatalogViewController>();
  collectionView->delegate = delegates;
  auto weak = weak_from_base<CatalogViewController>();
  dataSource = std::make_shared<DataSource>(
      collectionView, [](auto collection, IndexPath path, const auto &model) {
        auto cell = std::dynamic_pointer_cast<MangaCell>(
            collection->dequeueReusableCellWithReuseIdentifier("MangaCell",
                                                               path));
        cell->setup(model);
        return cell;
      });
  collectionView->dataSource = dataSource;
  navigationItem()->setLargeTitleDisplayMode(
      UINavigationItemLargeTitleDisplayMode::always);
  searchController = new_shared<UISearchController>();
  searchController->searchBar()->setPlaceholder("Поиск");
  searchController->delegate = delegates;
  searchController->searchResultsUpdater = delegates;
  orderButtonItem = std::make_shared<UIBarButtonItem>();
  orderButtonItem->setImage(
      UIImage::systemImageNamed("arrow.up.arrow.down.circle"));
  filterButtonItem = std::make_shared<UIBarButtonItem>();
  filterButtonItem->setPrimaryAction(UIAction("", [weak] {
    if (auto self = weak.lock())
      self->viewModel->showFilters();
  }));
  disposeBag.push_back(viewModel->items.bind([weak](const auto &models) {
    if (auto self = weak.lock())
      self->applyModels(models);
  }));
  disposeBag.push_back(
      viewModel->isSearchAvailable.bind([weak](bool available) {
        if (auto self = weak.lock()) {
          self->navigationItem()->setSearchController(
              available ? self->searchController : nullptr);
          self->collectionView->setContentOffset({0, -200}, false);
        }
      }));
  disposeBag.push_back(
      viewModel->isFiltersAvailable.bind([weak](bool available) {
        if (auto self = weak.lock())
          self->navigationItem()->setTrailingItemGroups(
              available ? std::vector{UIBarButtonItemGroup::fixedGroup(
                              {self->orderButtonItem, self->filterButtonItem})}
                        : std::vector<std::shared_ptr<UIBarButtonItemGroup>>{});
      }));
  disposeBag.push_back(viewModel->sortTypes.bind([weak](const auto &sorts) {
    if (auto self = weak.lock())
      self->applyOrderMenu(sorts, self->viewModel->sortType);
  }));
  disposeBag.push_back(viewModel->filters.bind([weak](const auto &filters) {
    if (auto self = weak.lock())
      self->filterButtonItem->setImage(UIImage::systemImageNamed(
          filters.empty() ? "line.3.horizontal.decrease.circle"
                          : "line.3.horizontal.decrease.circle.fill"));
  }));
  BaseViewController::viewDidLoad();
  viewModel->binding();
}
void CatalogViewController::viewDidLayoutSubviews() {
  collectionView->setFrame(view()->bounds());
  BaseViewController::viewDidLayoutSubviews();
}
void CatalogViewController::viewLayoutMarginsDidChange() {
  BaseViewController::viewLayoutMarginsDidChange();
  if (collectionView)
    std::dynamic_pointer_cast<UICollectionViewFlowLayout>(
        collectionView->collectionViewLayout())
        ->setMinimumInteritemSpacing(systemMinimumLayoutMargins().left);
}
void CatalogViewController::applyModels(
    const CatalogViewModel::Models &models) {
  dataSource->update(collectionView, models);
}
void CatalogViewController::applyOrderMenu(
    const std::vector<ApiMangaIdModel> &sorts, const ApiMangaIdModel &current) {
  std::vector<std::shared_ptr<UIMenuElement>> actions;
  for (const auto &sort : sorts) {
    auto action = std::make_shared<UIAction>(
        sort.name, [weak = weak_from_base<CatalogViewController>(), sort] {
          if (auto self = weak.lock())
            self->viewModel->setSortType(sort);
        });
    action->setState(sort == current ? UIMenuElementState::on
                                     : UIMenuElementState::off);
    actions.push_back(action);
  }
  orderButtonItem->setMenu(UIMenu::menuWithTitle("", std::move(actions)));
}
} // namespace ReManga
