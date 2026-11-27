#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "Utils/Properties.h"
namespace ReManga {
class ProfileActiveBackendViewModel : public MvvmViewModel {
public:
  ProfileActiveBackendViewModel() {
    title.accept("Главный ресурс");
    detailsTitle.accept(
        Properties::backendTitle(Properties::shared().backendKey.value()));
    disposeBag.push_back(
        Properties::shared().backendKey.bind([this](const auto &key) {
          detailsTitle.accept(Properties::backendTitle(key));
        }));
  }
  BehaviorRelay<std::string> detailsTitle{std::string{}};
  std::vector<std::string> backends = {"remanga", "newmanga", "mangadex"};
  void selectBackend(const std::string &key) {
    Properties::shared().selectBackend(key);
  }
  bool canBeSelected() const override { return false; }
  std::string reusableId() const override { return "ProfileActiveBackendCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
