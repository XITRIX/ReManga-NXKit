#pragma once
#include "Base/BaseViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionSectionModel.h"
#include "services/Services.hpp"

namespace ReManga {
class ProfileDetailsViewModel : public BaseViewModel {
public:
  using Items = std::vector<std::shared_ptr<MvvmCollectionSectionModel>>;
  explicit ProfileDetailsViewModel(std::shared_ptr<Services>);
  BehaviorRelay<Items> items{Items{}};
  std::function<void()> showBookmarks;
  std::function<void()> dismissProfile;
  void binding();
  void itemSelected(const std::shared_ptr<MvvmViewModel> &);

private:
  std::shared_ptr<Services> services;
  void deauth();
};
} // namespace ReManga
