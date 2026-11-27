#pragma once
#include "Base/BaseViewController.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewLayout.h"
#include "DownloadDetailsViewModel.h"
namespace ReManga {
class DownloadDetailsViewController
    : public BaseViewController<DownloadDetailsViewModel> {
public:
  explicit DownloadDetailsViewController(
      std::shared_ptr<DownloadDetailsViewModel> vm)
      : BaseViewController(vm) {
    setTitle(vm->title.value());
    navigationItem()->setLargeTitleDisplayMode(
        NXKit::UINavigationItemLargeTitleDisplayMode::never);
  }
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;
  void viewWillAppear(bool) override;

private:
  class Delegates;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<NXKit::UICollectionView> collectionView;
  std::shared_ptr<MvvmCollectionViewDataSource> dataSource;
};
} // namespace ReManga
