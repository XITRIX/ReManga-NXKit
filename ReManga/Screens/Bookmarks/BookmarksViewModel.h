#pragma once
#include "Screens/Catalog/Cells/MangaCell/MangaCellViewModel.h"

namespace ReManga {
class BookmarksViewModel : public BaseViewModel {
public:
  using Items = std::vector<std::shared_ptr<MangaCellViewModel>>;
  explicit BookmarksViewModel(std::shared_ptr<Services>);
  BehaviorRelay<Items> items{Items{}};
  BehaviorRelay<std::vector<ApiMangaBookmarkModel>> bookmarkTypes{{}};
  BehaviorRelay<std::optional<ApiMangaBookmarkModel>> selectedBookmarkType{std::nullopt};
  std::function<void(const Manga &)> navigateToDetails;

  void binding();
  void reload();
  void showDetails(const std::shared_ptr<MangaCellViewModel> &);

private:
  std::shared_ptr<Services> services;
  Items allItems;
  size_t generation = 0;
  void publishItems();
};
} // namespace ReManga
