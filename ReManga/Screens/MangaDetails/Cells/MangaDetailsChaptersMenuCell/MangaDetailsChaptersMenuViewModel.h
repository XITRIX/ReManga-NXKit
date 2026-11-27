#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
#include <UIKit.h>
namespace ReManga {
class MangaDetailsChaptersMenuViewModel : public MvvmViewModel {
public:
  BehaviorRelay<bool> downloadState{false}, chaptersReverted{false};
  std::function<void()> downloadSelected, selectAll;
  void downloadButtonTap() {
    if (downloadState.value() && downloadSelected)
      downloadSelected();
    downloadState.accept(!downloadState.value());
  }
  void downloadCancelTap() { downloadState.accept(false); }
  void revertChapters() { chaptersReverted.accept(true); }
  void unrevertChapters() { chaptersReverted.accept(false); }
  std::string reusableId() const override {
    return "MangaDetailsChaptersMenuCell";
  }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
