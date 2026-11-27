#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
#include <UIKit.h>
namespace ReManga {
class MangaDetailsLoadingPlaceholderViewModel : public MvvmViewModel {
public:
  BehaviorRelay<bool> isLoading{true}, isCompact{false};
  std::string reusableId() const override {
    return "MangaDetailsLoadingPlaceholderCell";
  }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
