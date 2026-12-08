#pragma once
#include "Base/BaseViewController.h"
#include "BookmarksViewModel.h"

namespace ReManga {
class BookmarksViewController : public BaseViewController<BookmarksViewModel> {
public:
  BookmarksViewController(std::shared_ptr<BookmarksViewModel>, std::shared_ptr<Services>);
  void viewDidLoad() override;
  void viewWillAppear(bool) override;
  void viewDidLayoutSubviews() override;
  void viewLayoutMarginsDidChange() override;

private:
  class Delegates;
  using DataSource = NXKit::UICollectionViewDiffableDataSource<int, std::shared_ptr<MangaCellViewModel>>;
  std::shared_ptr<Services> services;
  std::shared_ptr<NXKit::UICollectionView> collectionView;
  std::shared_ptr<NXKit::UICollectionViewFlowLayout> flowLayout;
  std::shared_ptr<NXKit::UIBarButtonItem> filterButton;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<DataSource> dataSource;
  void applyModels(const BookmarksViewModel::Items &);
  void setupFilterSelectionMenu();
};
} // namespace ReManga
