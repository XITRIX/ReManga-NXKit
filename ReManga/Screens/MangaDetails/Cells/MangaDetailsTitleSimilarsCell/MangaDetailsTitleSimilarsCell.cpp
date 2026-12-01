#include "MangaDetailsTitleSimilarsCell.h"
#include <set>
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsTitleSimilarsViewModel::makeCell() const {
  return new_shared<MangaDetailsTitleSimilarsCell>();
}
void MangaDetailsTitleSimilarsViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &c) {
  std::dynamic_pointer_cast<MangaDetailsTitleSimilarsCell>(c)->setup(
      std::static_pointer_cast<MangaDetailsTitleSimilarsViewModel>(
          shared_from_this()));
}
class MangaDetailsTitleSimilarsCell::Delegates
    : public UICollectionViewDelegate {
public:
  std::weak_ptr<MangaDetailsTitleSimilarsCell> parent;
  void collectionViewDidSelectItemAtIndexPath(
      const std::shared_ptr<UICollectionView> &, IndexPath p) override {
    if (auto self = parent.lock(); self && self->viewModel)
      if (auto item = self->dataSource->itemIdentifierForIndexPath(p);
          item && self->viewModel->selected)
        self->viewModel->selected((*item)->model);
  }
};
MangaDetailsTitleSimilarsCell::MangaDetailsTitleSimilarsCell() {
  auto flow = std::make_shared<UICollectionViewFlowLayout>();
  flow->setScrollDirection(UICollectionViewScrollDirection::horizontal);
  flow->setItemSize({158 / 1.41f, 200});
  flow->setMinimumLineSpacing(16);
  flow->setMinimumInteritemSpacing(0);
  collectionView = new_shared<UICollectionView>(NXRect{}, flow);
  collectionView->setAlwaysBounceHorizontal(true);
  collectionView->setContentInsetAdjustmentBehavior(
      UIScrollViewContentInsetAdjustmentBehavior::scrollableAxes);
  // The reference cell pins the carousel to the row edges.
  addSubview(collectionView);
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak_from_base<MangaDetailsTitleSimilarsCell>();
  collectionView->delegate = delegates;
}
void MangaDetailsTitleSimilarsCell::setup(
    const std::shared_ptr<MangaDetailsTitleSimilarsViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  collectionView->registerClass(
      [s = vm->services] { return new_shared<MangaCell>(s); }, "MangaCell");
  dataSource = std::make_shared<DataSource>(
      collectionView, [](auto c, auto p, const auto &model) {
        auto cell = std::dynamic_pointer_cast<MangaCell>(
            c->dequeueReusableCellWithReuseIdentifier("MangaCell", p));
        cell->setup(model);
        return cell;
      });
  collectionView->dataSource = dataSource;
  disposeBag.push_back(vm->similars.bind(
      [weak = weak_from_base<MangaDetailsTitleSimilarsCell>()](
          const auto &models) {
        if (auto self = weak.lock()) {
          DataSource::Snapshot snapshot;
          snapshot.appendSections({0});
          std::set<std::string> ids;
          for (const auto &m : models)
            if (ids.insert(m.slug).second)
              snapshot.appendItems({std::make_shared<MangaCellViewModel>(m)});
          self->dataSource->apply(snapshot);
        }
      }));
}
void MangaDetailsTitleSimilarsCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  collectionView->setFrame(bounds());
  auto insets = layoutMargins() - safeAreaInsets();
  collectionView->setContentInset({0, insets.left, 0, insets.right});
  collectionView->setHorizontalScrollIndicatorInsets(
      {0, insets.left, 0, insets.right});
}
} // namespace ReManga
