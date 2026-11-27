#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
#include <UIKit.h>
namespace ReManga {
class DetailsHeaderCapViewModel : public MvvmViewModel {
public:
  BehaviorRelay<std::string> rating{std::string("--")},
      likes{std::string("--")}, sees{std::string("--")},
      bookmarks{std::string("--")};
  std::string reusableId() const override { return "DetailsHeaderCap"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
