#pragma once
#include "Base/BaseViewController.h"
#include "ProfileViewModel.h"
namespace ReManga {
class ProfileViewController : public BaseViewController<ProfileViewModel> {
public:
  explicit ProfileViewController(std::shared_ptr<ProfileViewModel> vm)
      : BaseViewController(vm) {
    setTitle(vm->title.value());
  }
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;
  void viewWillAppear(bool) override;
  void dismissKeyboard() { view()->endEditing(true); }
  std::shared_ptr<NXKit::UICollectionView> collectionView;

private:
  class Delegates;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<MvvmCollectionViewDataSource> dataSource;
};
} // namespace ReManga
