#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
#include <UIKit.h>
namespace ReManga {
class MangaDetailsDescriptionTextViewModel : public MvvmViewModel {
public:
  BehaviorRelay<std::optional<NXKit::NSAttributedString>> text{
      std::optional<NXKit::NSAttributedString>{}};
  BehaviorRelay<bool> isExpanded{false};
  std::string reusableId() const override {
    return "MangaDetailsDescriptionTextCell";
  }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
