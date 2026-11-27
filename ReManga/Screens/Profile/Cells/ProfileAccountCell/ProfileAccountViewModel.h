#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "Classes/Utils/Image.h"
#include "Utils/Properties.h"
namespace ReManga {
class ProfileAccountViewModel : public MvvmViewModel {
public:
  ProfileAccountViewModel() {}
  BehaviorRelay<std::optional<std::string>> subtitle{
      std::optional<std::string>{}};
  BehaviorRelay<std::optional<Image>> image{std::optional<Image>{}};
  bool canBeSelected() const override { return false; }
  std::string reusableId() const override { return "ProfileAccountCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
