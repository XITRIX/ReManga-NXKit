#pragma once
#include "CatalogFilterHeaderViewModel.h"
#include "Classes/Impls/MvvmCollectionViewListCell.h"
namespace ReManga {
class CatalogFilterHeaderCell
    : public MvvmCollectionViewListCell<CatalogFilterHeaderViewModel> {
public:
  CatalogFilterHeaderCell() {
    NXKit::UICellAccessory::OutlineDisclosureOptions options;
    options.style =
        NXKit::UICellAccessory::OutlineDisclosureOptions::Style::header;
    setAccessories({NXKit::UICellAccessory::outlineDisclosure(options)});
  }
  void setup(const std::shared_ptr<CatalogFilterHeaderViewModel> &) override;
};
} // namespace ReManga
