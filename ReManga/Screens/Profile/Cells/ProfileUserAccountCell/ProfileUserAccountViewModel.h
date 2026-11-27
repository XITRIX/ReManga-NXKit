#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "Utils/Properties.h"
namespace ReManga {
class ProfileUserAccountViewModel : public MvvmViewModel {
public:
  explicit ProfileUserAccountViewModel(std::shared_ptr<Services> services = {})
      : services(std::move(services)) {}
  std::shared_ptr<Services> services;
  BehaviorRelay<std::optional<std::string>> currency{
      std::optional<std::string>{}},
      image{std::optional<std::string>{}};
  std::function<void()> selectAction;
  bool canBeSelected() const override { return bool(selectAction); }
  std::string reusableId() const override { return "ProfileUserAccountCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
