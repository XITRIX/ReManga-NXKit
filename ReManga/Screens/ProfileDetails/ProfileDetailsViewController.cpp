#include "ProfileDetailsViewController.h"
using namespace NXKit;

namespace ReManga {
class ProfileDetailsViewController::Delegates : public UICollectionViewDelegate {
public:
  std::weak_ptr<ProfileDetailsViewController> parent;
  std::optional<bool> collectionViewCanFocusItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    if (auto self = parent.lock())
      if (auto item = self->dataSource->itemIdentifierForIndexPath(path))
        return (*item)->canBeSelected();
    return false;
  }
  void collectionViewDidSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    if (auto self = parent.lock())
      if (auto item = self->dataSource->itemIdentifierForIndexPath(path))
        self->viewModel->itemSelected(*item);
  }
};

ProfileDetailsViewController::ProfileDetailsViewController(std::shared_ptr<ProfileDetailsViewModel> vm)
    : BaseViewController(std::move(vm)) {
  setTitle(viewModel->title.value());
}
void ProfileDetailsViewController::viewDidLoad() {
  navigationItem()->setLargeTitleDisplayMode(UINavigationItemLargeTitleDisplayMode::never);
  collectionView = new_shared<UICollectionView>(NXRect{}, std::make_shared<UICollectionViewFlowLayout>());
  collectionView->setBackgroundColor(UIColor::systemGroupedBackground);
  collectionView->setRemembersLastFocusedIndexPath(true);
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  dataSource = std::make_shared<MvvmCollectionViewDataSource>(collectionView);
  collectionView->dataSource = dataSource;
  collectionView->setCollectionViewLayout(std::make_shared<MvvmCollectionViewLayout>(dataSource));
  auto weak = weak_from_base<ProfileDetailsViewController>();
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak;
  collectionView->delegate = delegates;
  disposeBag.push_back(viewModel->items.bind([weak](const auto &items) {
    if (auto self = weak.lock())
      self->dataSource->applyModels(items);
  }));
  BaseViewController::viewDidLoad();
  viewModel->binding();
}
void ProfileDetailsViewController::viewDidLayoutSubviews() {
  collectionView->setFrame(view()->bounds());
  BaseViewController::viewDidLayoutSubviews();
}
void ProfileDetailsViewController::viewWillAppear(bool animated) {
  BaseViewController::viewWillAppear(animated);
  if (dataSource)
    dataSource->deselectItems();
}
} // namespace ReManga
