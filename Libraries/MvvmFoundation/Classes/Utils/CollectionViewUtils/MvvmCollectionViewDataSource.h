#pragma once
#include "MvvmCollectionSectionModel.h"
#include <UICollectionViewDiffableDataSource.h>
#include <UICollectionViewListCell.h>
#include <set>
namespace ReManga {
class MvvmCollectionViewDataSource
    : public NXKit::UICollectionViewDiffableDataSource<
          std::shared_ptr<MvvmCollectionSectionModel>,
          std::shared_ptr<MvvmViewModel>> {
public:
  NXKit::UICollectionLayoutListSwipeActionsConfigurationProvider
      leadingSwipeActionsConfigurationProvider,
      trailingSwipeActionsConfigurationProvider;
  using Super = NXKit::UICollectionViewDiffableDataSource<
      std::shared_ptr<MvvmCollectionSectionModel>,
      std::shared_ptr<MvvmViewModel>>;
  explicit MvvmCollectionViewDataSource(
      std::shared_ptr<NXKit::UICollectionView> collection)
      : Super(collection,
              [](auto collection, auto path, const auto &vm) {
                auto cell = collection->dequeueReusableCellWithReuseIdentifier(
                    vm->reusableId(), path);
                vm->setupCell(cell);
                return cell;
              }),
        collectionView(collection) {
    supplementaryViewProvider = [this](auto collection, const std::string &kind,
                                       auto path) {
      auto registration = NXKit::UICollectionView::SupplementaryRegistration<
          NXKit::UICollectionViewListCell>(
          kind, [this](auto cell, const auto &, auto path) {
            auto sections = snapshot().sectionIdentifiers();
            auto config = NXKit::UIListContentConfiguration::header();
            config.text = sections.at(path.section())->header;
            cell->setContentConfiguration(config);
          });
      return collection->dequeueConfiguredReusableSupplementary(registration,
                                                                path);
    };
  }
  void
  registerModels(const std::vector<std::shared_ptr<MvvmViewModel>> &models) {
    if (auto collection = collectionView.lock())
      for (const auto &model : models)
        if (registered.insert(model->reusableId()).second)
          collection->registerClass([model] { return model->makeCell(); },
                                    model->reusableId());
  }
  void
  applyModels(const std::vector<std::shared_ptr<MvvmCollectionSectionModel>>
                  &sections) {
    auto collection = collectionView.lock();
    Snapshot snapshot;
    snapshot.appendSections(sections);
    for (const auto &section : sections) {
      registerModels(section->items);
      snapshot.appendItems(section->items, section);
    }
    apply(std::move(snapshot));
  }
  void appendModels(const std::vector<std::shared_ptr<MvvmViewModel>> &models) {
    registerModels(models);
    appendItemsToLastSection(models);
  }
  void deselectItems() {
    if (auto collection = collectionView.lock())
      for (auto path : collection->indexPathsForSelectedItems())
        collection->deselectItemAtIndexPath(path, true);
  }

private:
  std::weak_ptr<NXKit::UICollectionView> collectionView;
  std::set<std::string> registered;
};
} // namespace ReManga
