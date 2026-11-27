#pragma once
#include "Base/BaseViewController.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewLayout.h"
#include "HistoryViewModel.h"
namespace ReManga {
class HistoryViewController : public BaseViewController<HistoryViewModel> {
public:
  explicit HistoryViewController(std::shared_ptr<HistoryViewModel> vm)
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
