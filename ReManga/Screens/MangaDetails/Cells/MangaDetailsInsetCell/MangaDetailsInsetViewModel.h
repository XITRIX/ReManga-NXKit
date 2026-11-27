#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
#include <UIKit.h>
namespace ReManga {
class MangaDetailsInsetViewModel : public MvvmViewModel {
public:
  BehaviorRelay<NXKit::NXFloat> height{0};
  std::string reusableId() const override { return "MangaDetailsInsetCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
