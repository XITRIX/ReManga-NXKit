#pragma once
#include "Base/BaseViewController.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewLayout.h"
#include "DownloadsViewModel.h"
namespace ReManga {
class DownloadsViewController : public BaseViewController<DownloadsViewModel> {
public:
  explicit DownloadsViewController(std::shared_ptr<DownloadsViewModel> vm)
      : BaseViewController(vm) {
    setTitle(vm->title.value());
  }
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;
  void viewWillAppear(bool) override;
  std::shared_ptr<NXKit::UICollectionView> collectionView;

private:
  class Delegates;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<MvvmCollectionViewDataSource> dataSource;
};
} // namespace ReManga
