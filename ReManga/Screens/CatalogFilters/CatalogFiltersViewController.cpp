#include "CatalogFiltersViewController.h"
#include "Cells/CatalogFilterHeaderCell/CatalogFilterHeaderCell.h"
using namespace NXKit;
namespace ReManga {
class CatalogFiltersViewController::Delegates
    : public UICollectionViewDelegate {
public:
  std::weak_ptr<CatalogFiltersViewController> parent;
  void update() {
    if (auto self = parent.lock()) {
      auto selected = self->viewModel->selectedItems.value();
      // A collapsed section's selected model identifiers remain selected even
      // though UIKit has no visible index paths for its descendants.
      for (int section = 0; section < self->collectionView->numberOfSections();
           ++section)
        if (self->collectionView->numberOfItemsInSection(section) > 1)
          std::erase_if(selected,
                        [&](auto p) { return p.section() == section; });
      for (auto path : self->collectionView->indexPathsForSelectedItems())
        if (path.item() > 0)
          selected.push_back(path);
      self->viewModel->applySelection(selected);
    }
  }
  void collectionViewDidSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath) override {
    update();
  }
  void collectionViewDidDeselectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath) override {
    update();
  }
};
void CatalogFiltersViewController::viewDidLoad() {
  collectionView = new_shared<UICollectionView>(
      NXRect{}, std::make_shared<UICollectionViewFlowLayout>());
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  dataSource = std::make_shared<MvvmCollectionViewDataSource>(collectionView);
  collectionView->dataSource = dataSource;
  collectionView->setCollectionViewLayout(
      std::make_shared<MvvmCollectionViewLayout>(
          dataSource,
          UICollectionLayoutListConfiguration::HeaderMode::firstItemInSection));
  collectionView->setBounces(false);
  collectionView->setAlwaysBounceVertical(true);
  collectionView->setAllowsMultipleSelection(true);
  auto weak = weak_from_base<CatalogFiltersViewController>();
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak;
  collectionView->delegate = delegates;
  auto dismissButtonItem = std::make_shared<UIBarButtonItem>(
      UIBarButtonSystemItem::close, UIAction("", [weak] {
        if (auto self = weak.lock())
          self->dismiss(true);
      }));
  navigationItem()->setTrailingItemGroups(
      {UIBarButtonItemGroup::fixedGroup({dismissButtonItem})});
  auto config = UIButtonConfiguration::filledButtonConfiguration();
  config.setTitle("Очистить");
  config.setButtonSize(UIButtonConfigurationSize::small);
  config.setTitleTextAttributesTransformer([](auto attributes) {
    attributes.fontSize = 17;
    attributes.fontWeight = UIFontWeightSemibold;
    return attributes;
  });
  clearButton =
      UIButton::buttonWithConfiguration(config, UIAction("", [weak] {
                                          if (auto self = weak.lock())
                                            self->viewModel->clearFilters();
                                        }));
  view()->addSubview(clearButton);
  disposeBag.push_back(viewModel->sections.bind([weak](const auto &sections) {
    if (auto self = weak.lock())
      self->apply(sections);
  }));
  disposeBag.push_back(viewModel->filters.bind([weak](const auto &filters) {
    if (auto self = weak.lock())
      self->clearButton->setEnabled(!filters.empty());
  }));
  viewModel->deselectAll = [weak] {
    if (auto self = weak.lock())
      self->deselectAll();
  };
  dataSource->sectionSnapshotHandlers.willExpandItem = [weak](const auto &) {
    DispatchQueue::main()->async([weak] {
      if (auto self = weak.lock())
        self->applySelection();
    });
  };
  BaseViewController::viewDidLoad();
  bottomSheetBinding = applyBottomSheetDetents(
      shared_from_this(), collectionView, [weak] {
        if (auto self = weak.lock())
          return self->clearButton->bounds().height() + 16;
        return 16.f;
      });
  viewModel->reload();
}
void CatalogFiltersViewController::apply(
    const std::vector<std::shared_ptr<MvvmCollectionSectionModel>> &sections) {
  // The reference applies one hierarchical section snapshot per section.
  dataSource->applyModels({});
  for (const auto &section : sections) {
    auto header = std::make_shared<CatalogFilterHeaderViewModel>(section);
    dataSource->registerModels(section->items);
    dataSource->registerModels({header});
    MvvmCollectionViewDataSource::SectionSnapshot snapshot;
    snapshot.append({header});
    snapshot.append(section->items, header);
    dataSource->apply(std::move(snapshot), section);
  }
}
void CatalogFiltersViewController::applySelection() {
  for (auto path : collectionView->indexPathsForSelectedItems())
    collectionView->deselectItemAtIndexPath(path);
  for (auto path : viewModel->selectedItems.value())
    if (path.item() < collectionView->numberOfItemsInSection(path.section()))
      collectionView->selectItemAtIndexPath(path);
}
void CatalogFiltersViewController::deselectAll() {
  for (auto path : collectionView->indexPathsForSelectedItems())
    collectionView->deselectItemAtIndexPath(path, true);
}
void CatalogFiltersViewController::viewDidLayoutSubviews() {
  collectionView->setFrame(view()->bounds());
  const auto b = view()->bounds();
  const auto m = view()->layoutMargins();
  const auto safe = view()->safeAreaInsets();
  auto height = std::max(
      48.f,
      clearButton->sizeThatFits({b.width() - m.left - m.right, 1000}).height);
  clearButton->setFrame({m.left,
                         b.height() - std::max(16.f, safe.bottom) - height,
                         b.width() - m.left - m.right, height});
  auto inset = collectionView->contentInset();
  inset.bottom = height + 16;
  collectionView->setContentInset(inset);
  BaseViewController::viewDidLayoutSubviews();
}
} // namespace ReManga
