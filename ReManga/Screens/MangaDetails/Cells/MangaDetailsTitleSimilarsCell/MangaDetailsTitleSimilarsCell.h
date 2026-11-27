#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "MangaDetailsTitleSimilarsViewModel.h"
#include "Screens/Catalog/Cells/MangaCell/MangaCell.h"
namespace ReManga {
class MangaDetailsTitleSimilarsCell
    : public MvvmCollectionViewListCell<MangaDetailsTitleSimilarsViewModel> {
public:
  MangaDetailsTitleSimilarsCell();
  void
  setup(const std::shared_ptr<MangaDetailsTitleSimilarsViewModel> &) override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize s) override {
    return {s.width, 200};
  }
  void layoutSubviews() override;

private:
  class Delegates;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<NXKit::UICollectionView> collectionView;
  using DataSource = NXKit::UICollectionViewDiffableDataSource<
      int, std::shared_ptr<MangaCellViewModel>>;
  std::shared_ptr<DataSource> dataSource;
};
} // namespace ReManga
