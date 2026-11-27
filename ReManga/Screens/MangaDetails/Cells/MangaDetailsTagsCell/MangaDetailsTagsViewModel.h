#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
namespace ReManga {
class MangaDetailsTagsViewModel : public MvvmViewModel {
public:
  BehaviorRelay<std::vector<Tag>> tags{std::vector<Tag>{}};
  BehaviorRelay<bool> isExpanded{false};
  std::function<void(Tag)> tagSelected;
  std::string reusableId() const override { return "MangaDetailsTagsCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
