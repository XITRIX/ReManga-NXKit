#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
namespace ReManga {
class DownloadDetailsChapterViewModel : public MvvmViewModel {
public:
  explicit DownloadDetailsChapterViewModel(Chapter c) : model(std::move(c)) {}
  Chapter model;
  BehaviorRelay<std::optional<NXKit::NXFloat>> progress{
      std::optional<NXKit::NXFloat>{}};
  std::string reusableId() const override {
    return "DownloadDetailsChapterCell";
  }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
