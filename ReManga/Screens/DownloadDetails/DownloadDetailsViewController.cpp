#include "DownloadDetailsViewController.h"
using namespace NXKit;
namespace ReManga {
class DownloadDetailsViewController::Delegates
    : public UICollectionViewDelegate {
public:
  std::weak_ptr<DownloadDetailsViewController> parent;
  std::optional<bool> collectionViewCanFocusItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &collection, IndexPath path) override {
    return collectionViewShouldSelectItemAtIndexPath(collection, path);
  }
  bool collectionViewShouldSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath p) override {
    if (auto self = parent.lock())
      if (auto vm = self->dataSource->itemIdentifierForIndexPath(p))
        return self->viewModel->canSelectItem(*vm);
    return false;
  }
  void collectionViewDidSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath p) override {
    if (auto self = parent.lock())
      if (auto vm = self->dataSource->itemIdentifierForIndexPath(p)) {
        self->viewModel->itemSelected(*vm);
        self->dataSource->deselectItems();
      }
  }
};
void DownloadDetailsViewController::viewDidLoad() {
  collectionView = new_shared<UICollectionView>(
      NXRect{}, std::make_shared<UICollectionViewFlowLayout>());
  collectionView->setBackgroundColor(UIColor::systemBackground);
  collectionView->setRemembersLastFocusedIndexPath(true);
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  dataSource = std::make_shared<MvvmCollectionViewDataSource>(collectionView);
  dataSource->trailingSwipeActionsConfigurationProvider =
      [weak = weak_from_base<DownloadDetailsViewController>()](IndexPath path) {
        auto self = weak.lock();
        if (!self)
          return std::shared_ptr<UISwipeActionsConfiguration>{};
        auto vm = self->dataSource->itemIdentifierForIndexPath(path);
        if (!vm || !self->viewModel->canSelectItem(*vm))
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
  delegates->parent = weak_from_base<DownloadDetailsViewController>();
  collectionView->delegate = delegates;
  disposeBag.push_back(viewModel->items.bind(
      [weak =
           weak_from_base<DownloadDetailsViewController>()](const auto &items) {
        if (auto self = weak.lock())
          self->dataSource->applyModels(items);
      }));
  BaseViewController::viewDidLoad();
  viewModel->reload();
}
void DownloadDetailsViewController::viewDidLayoutSubviews() {
  collectionView->setFrame(view()->bounds());
  BaseViewController::viewDidLayoutSubviews();
}
void DownloadDetailsViewController::viewWillAppear(bool a) {
  BaseViewController::viewWillAppear(a);
  if (dataSource)
    dataSource->deselectItems();
  viewModel->reload();
}
} // namespace ReManga
