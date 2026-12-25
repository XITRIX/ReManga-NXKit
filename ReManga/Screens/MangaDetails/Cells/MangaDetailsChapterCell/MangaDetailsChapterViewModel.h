#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "model/Models.hpp"
#include <UIKit.h>
namespace ReManga {
class MangaDetailsChapterViewModel : public MvvmViewModel {
public:
  Chapter model;
  bool likePending = false;
  BehaviorRelay<std::string> id{std::string{}}, tome{std::string{}},
      chapter{std::string{}}, team{std::string{}}, date{std::string{}};
  BehaviorRelay<bool> isReaded{false}, isLiked{false}, isAvailable{true};
  BehaviorRelay<std::optional<NXKit::NXFloat>> loadingProgress{
      std::optional<NXKit::NXFloat>{}};
  BehaviorRelay<std::optional<bool>> unlocked{std::optional<bool>{}};
  void prepare(const Chapter &value);
  std::string reusableId() const override { return "MangaDetailsChapterCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
