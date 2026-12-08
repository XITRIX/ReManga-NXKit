#include "DownloadsViewController.h"
using namespace NXKit;
namespace ReManga {
class DownloadsViewController::Delegates : public UICollectionViewDelegate {
public:
  std::weak_ptr<DownloadsViewController> parent;
  void collectionViewDidSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath path) override {
    if (auto self = parent.lock())
      if (auto vm = self->dataSource->itemIdentifierForIndexPath(path))
        self->viewModel->itemSelected(*vm);
  }
};
void DownloadsViewController::viewDidLoad() {
  collectionView = new_shared<UICollectionView>(
      NXRect{}, std::make_shared<UICollectionViewFlowLayout>());
  collectionView->setBackgroundColor(UIColor::systemBackground);
  collectionView->setRemembersLastFocusedIndexPath(true);
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  dataSource = std::make_shared<MvvmCollectionViewDataSource>(collectionView);
  dataSource->trailingSwipeActionsConfigurationProvider =
      [weak = weak_from_base<DownloadsViewController>()](IndexPath path) {
        auto self = weak.lock();
        if (!self)
          return std::shared_ptr<UISwipeActionsConfiguration>{};
        auto vm = self->dataSource->itemIdentifierForIndexPath(path);
        if (!vm)
          return std::shared_ptr<UISwipeActionsConfiguration>{};
        auto action = std::make_shared<UIContextualAction>(
            UIContextualActionStyle::destructive, "Удалить",
            [weak, model = *vm](auto, auto, auto complete) {
              if (auto self = weak.lock())
                self->viewModel->deleteModel(model);
              complete(true);
            });
        return std::make_shared<UISwipeActionsConfiguration>(
            std::vector{action});
      };
  collectionView->dataSource = dataSource;
  collectionView->setCollectionViewLayout(
      std::make_shared<MvvmCollectionViewLayout>(dataSource));
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak_from_base<DownloadsViewController>();
  collectionView->delegate = delegates;
  disposeBag.push_back(viewModel->items.bind(
      [weak = weak_from_base<DownloadsViewController>()](const auto &sections) {
        if (auto self = weak.lock())
          self->dataSource->applyModels(sections);
      }));
  BaseViewController::viewDidLoad();
  viewModel->reload();
}
void DownloadsViewController::viewDidLayoutSubviews() {
  collectionView->setFrame(view()->bounds());
  BaseViewController::viewDidLayoutSubviews();
}
void DownloadsViewController::viewWillAppear(bool animated) {
  BaseViewController::viewWillAppear(animated);
  if (dataSource)
    dataSource->deselectItems();
  viewModel->reload();
}
} // namespace ReManga
