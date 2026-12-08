#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include <UIImage.h>

namespace ReManga {
class ProfileDetailsButtonViewModel : public MvvmViewModel {
public:
  enum class Style { normal, tinted, destructive };
  Style style = Style::normal;
  bool disclosure = false;
  std::shared_ptr<NXKit::UIImage> image;
  std::function<void()> selectAction;
  bool canBeSelected() const override { return bool(selectAction); }
  std::string reusableId() const override { return "ProfileDetailsButtonCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
