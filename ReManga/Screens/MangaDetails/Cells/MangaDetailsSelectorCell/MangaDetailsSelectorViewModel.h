#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
#include <UIKit.h>
namespace ReManga {
class MangaDetailsSelectorViewModel : public MvvmViewModel {
public:
  BehaviorRelay<std::vector<std::string>> segments{
      std::vector<std::string>{"Описание", "Главы", "Коментарии"}};
  BehaviorRelay<int> selected{0};
  std::string reusableId() const override { return "MangaDetailsSelectorCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
