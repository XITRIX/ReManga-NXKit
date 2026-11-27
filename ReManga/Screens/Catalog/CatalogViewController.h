#pragma once
#include "Base/BaseViewController.h"
#include "CatalogViewModel.h"
namespace ReManga {
class CatalogViewController : public BaseViewController<CatalogViewModel> {
public:
  CatalogViewController(std::shared_ptr<CatalogViewModel>,
                        std::shared_ptr<Services>);
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;
  void viewLayoutMarginsDidChange() override;
  std::shared_ptr<NXKit::UICollectionView> collectionView;
  std::shared_ptr<NXKit::UISearchController> searchController;

private:
  class Delegates;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<Services> services;
  std::shared_ptr<NXKit::UIBarButtonItem> filterButtonItem, orderButtonItem;
  using DataSource = NXKit::UICollectionViewDiffableDataSource<
      int, std::shared_ptr<MangaCellViewModel>>;
  std::shared_ptr<DataSource> dataSource;
  void applyModels(const CatalogViewModel::Models &);
  void applyOrderMenu(const std::vector<ApiMangaIdModel> &,
                      const ApiMangaIdModel &);
};
} // namespace ReManga
