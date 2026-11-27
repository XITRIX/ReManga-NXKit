#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "Utils/Properties.h"
namespace ReManga {
class ProfileColorPickerViewModel : public MvvmViewModel {
public:
  ProfileColorPickerViewModel() {}

  bool canBeSelected() const override { return false; }
  std::string reusableId() const override { return "ProfileColorPickerCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
