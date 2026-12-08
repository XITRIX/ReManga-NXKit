#pragma once
#include "Base/BaseViewController.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewLayout.h"
#include "ProfileDetailsViewModel.h"

namespace ReManga {
class ProfileDetailsViewController : public BaseViewController<ProfileDetailsViewModel> {
public:
  explicit ProfileDetailsViewController(std::shared_ptr<ProfileDetailsViewModel>);
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;
  void viewWillAppear(bool) override;

private:
  class Delegates;
  std::shared_ptr<NXKit::UICollectionView> collectionView;
  std::shared_ptr<MvvmCollectionViewDataSource> dataSource;
  std::shared_ptr<Delegates> delegates;
};
} // namespace ReManga
