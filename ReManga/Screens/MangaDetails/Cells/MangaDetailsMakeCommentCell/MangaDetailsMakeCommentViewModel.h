#pragma once
#include "Classes/Impls/MvvmViewModel.h"
namespace ReManga {
class MangaDetailsMakeCommentViewModel : public MvvmViewModel {
public:
  BehaviorRelay<std::string> commentText{std::string{}};
  std::string reusableId() const override {
    return "MangaDetailsMakeCommentCell";
  }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
