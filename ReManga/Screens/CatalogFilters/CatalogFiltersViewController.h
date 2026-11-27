#pragma once
#include "Base/BaseViewController.h"
#include "CatalogFiltersViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewLayout.h"
#include "Utils/Extensions/UIViewController+Extensions.h"
namespace ReManga {
class CatalogFiltersViewController
    : public BaseViewController<CatalogFiltersViewModel> {
public:
  explicit CatalogFiltersViewController(
      std::shared_ptr<CatalogFiltersViewModel> vm)
      : BaseViewController(vm) {
    setTitle(vm->title.value());
  }
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;
  std::shared_ptr<NXKit::UICollectionView> collectionView;

private:
  class Delegates;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<MvvmCollectionViewDataSource> dataSource;
  std::shared_ptr<NXKit::UIButton> clearButton;
  std::shared_ptr<BottomSheetBinding> bottomSheetBinding;
  void apply(const std::vector<std::shared_ptr<MvvmCollectionSectionModel>> &);
  void applySelection();
  void deselectAll();
};
} // namespace ReManga
