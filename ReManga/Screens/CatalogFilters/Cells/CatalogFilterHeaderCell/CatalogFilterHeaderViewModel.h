#pragma once
#include "Base/BaseViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionSectionModel.h"
namespace ReManga {
class CatalogFilterHeaderViewModel : public MvvmViewModel {
public:
  explicit CatalogFilterHeaderViewModel(
      std::shared_ptr<MvvmCollectionSectionModel> value)
      : section(std::move(value)) {
    title.accept(section->header);
  }
  std::shared_ptr<MvvmCollectionSectionModel> section;
  std::string reusableId() const override { return "CatalogFilterHeaderCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
