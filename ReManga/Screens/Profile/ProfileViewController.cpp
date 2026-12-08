#include "ProfileViewController.h"
using namespace NXKit;
namespace ReManga {
class ProfileViewController::Delegates : public UICollectionViewDelegate {
public:
  std::weak_ptr<ProfileViewController> parent;
  std::optional<bool> collectionViewCanFocusItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &collection, IndexPath path) override {
    return collectionViewShouldSelectItemAtIndexPath(collection, path);
  }
  bool collectionViewShouldSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    if (auto self = parent.lock())
      if (auto vm = self->dataSource->itemIdentifierForIndexPath(path))
        return (*vm)->canBeSelected();
    return false;
  }
  void collectionViewDidSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    if (auto self = parent.lock())
      if (auto vm = self->dataSource->itemIdentifierForIndexPath(path))
        self->viewModel->modelSelected(*vm);
  }
};
void ProfileViewController::viewDidLoad() {
  collectionView = new_shared<UICollectionView>(
      NXRect{}, std::make_shared<UICollectionViewFlowLayout>());
  collectionView->setBackgroundColor(UIColor::systemGroupedBackground);
  collectionView->setRemembersLastFocusedIndexPath(true);
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  dataSource = std::make_shared<MvvmCollectionViewDataSource>(collectionView);
  collectionView->dataSource = dataSource;
  collectionView->setCollectionViewLayout(
      std::make_shared<MvvmCollectionViewLayout>(dataSource));
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak_from_base<ProfileViewController>();
  collectionView->delegate = delegates;
  // setupNavigationItem in Swift deliberately leaves notificationButton out of
  // trailingItemGroups. There are no Profile navigation buttons to install.
  disposeBag.push_back(viewModel->items.bind(
      [weak = weak_from_base<ProfileViewController>()](const auto &sections) {
        if (auto self = weak.lock())
          self->dataSource->applyModels(sections);
      }));
  BaseViewController::viewDidLoad();
  viewModel->binding();
}
void ProfileViewController::viewDidLayoutSubviews() {
  collectionView->setFrame(view()->bounds());
  BaseViewController::viewDidLayoutSubviews();
}
void ProfileViewController::viewWillAppear(bool animated) {
  BaseViewController::viewWillAppear(animated);
  if (dataSource)
    dataSource->deselectItems();
  viewModel->willAppear();
}
} // namespace ReManga
