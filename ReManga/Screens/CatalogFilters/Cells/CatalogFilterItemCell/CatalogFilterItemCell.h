#pragma once
#include "CatalogFilterItemViewModel.h"
#include "Classes/Impls/MvvmCollectionViewListCell.h"
namespace ReManga {
class CatalogFilterItemCell
    : public MvvmCollectionViewListCell<CatalogFilterItemViewModel> {
public:
  CatalogFilterItemCell() {
    setAccessories({NXKit::UICellAccessory::multiselect(
        NXKit::UICellAccessory::Displayed::always)});
  }
  void setup(const std::shared_ptr<CatalogFilterItemViewModel> &) override;
};
} // namespace ReManga
