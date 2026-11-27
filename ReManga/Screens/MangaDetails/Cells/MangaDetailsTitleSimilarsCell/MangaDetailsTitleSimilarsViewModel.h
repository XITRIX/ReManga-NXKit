#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "services/Services.hpp"
namespace ReManga {
class MangaDetailsTitleSimilarsViewModel : public MvvmViewModel {
public:
  explicit MangaDetailsTitleSimilarsViewModel(std::shared_ptr<Services> s)
      : services(std::move(s)) {}
  std::shared_ptr<Services> services;
  BehaviorRelay<std::vector<Manga>> similars{std::vector<Manga>{}};
  std::function<void(Manga)> selected;
  std::string reusableId() const override {
    return "MangaDetailsTitleSimilarsCell";
  }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
