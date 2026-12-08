#pragma once
#include "Base/BaseViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewLayout.h"
namespace ReManga {
class Services;
class ProfileViewModel : public BaseViewModel {
public:
  explicit ProfileViewModel(std::shared_ptr<Services> services = {})
      : services(std::move(services)) {
    title.accept("Профиль");
  }
  BehaviorRelay<std::vector<std::shared_ptr<MvvmCollectionSectionModel>>> items{
      std::vector<std::shared_ptr<MvvmCollectionSectionModel>>{}};
  BehaviorRelay<bool> hasNewNotification{true};
  std::function<void(const std::string &)> showAuthScreen;
  std::function<void()> showProfileDetails;
  void binding();
  void willAppear();
  void reload();
  void modelSelected(const std::shared_ptr<MvvmViewModel> &);

private:
  std::shared_ptr<Services> services;
};
} // namespace ReManga
