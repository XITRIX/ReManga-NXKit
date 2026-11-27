#pragma once
#include "Classes/Impls/MvvmViewModel.h"
namespace ReManga {
class MangaReaderLoadNextViewModel : public MvvmViewModel {
public:
  BehaviorRelay<bool> nextAvailable{false};
  std::function<void()> loadNext;
  std::string reusableId() const override { return "MangaReaderLoadNextCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
