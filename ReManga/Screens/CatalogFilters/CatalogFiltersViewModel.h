#pragma once
#include "Base/BaseViewModel.h"
#include "Cells/CatalogFilterItemCell/CatalogFilterItemViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewDataSource.h"
#include "services/Services.hpp"
namespace ReManga {
class CatalogFiltersViewModel : public BaseViewModel {
public:
  CatalogFiltersViewModel(std::shared_ptr<Services> services,
                          BehaviorRelay<std::vector<Tag>> filters)
      : filters(std::move(filters)), services(std::move(services)) {
    title.accept("Фильтры");
  }
  BehaviorRelay<std::vector<Tag>> filters;
  BehaviorRelay<std::vector<NXKit::IndexPath>> selectedItems{
      std::vector<NXKit::IndexPath>{}};
  BehaviorRelay<std::vector<std::shared_ptr<MvvmCollectionSectionModel>>>
      sections{std::vector<std::shared_ptr<MvvmCollectionSectionModel>>{}};
  std::function<void()> deselectAll;
  void reload();
  void findSelectedFilters();
  void applySelection(const std::vector<NXKit::IndexPath> &);
  void clearFilters();

private:
  std::shared_ptr<Services> services;
};
} // namespace ReManga
