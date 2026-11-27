#pragma once
#include "Base/BaseViewModel.h"
#include "model/Models.hpp"
namespace ReManga {
class CatalogFilterItemViewModel : public MvvmViewModel {
public:
  explicit CatalogFilterItemViewModel(Tag value) : tag(std::move(value)) {
    title.accept(tag.name);
  }
  Tag tag;
  bool canBeSelected() const override { return true; }
  std::string reusableId() const override { return "CatalogFilterItemCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
