#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
#include <UIKit.h>
namespace ReManga {
class MangaDetailsHeaderViewModel : public MvvmViewModel {
public:
  explicit MangaDetailsHeaderViewModel(std::string text = "") {
    title.accept(std::move(text));
  }

  std::string reusableId() const override { return "MangaDetailsHeaderCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
