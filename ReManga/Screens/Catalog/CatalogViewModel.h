#pragma once
#include "Api/ReManga/ReMangaApi.h"
#include "Cells/MangaCell/MangaCellViewModel.h"
namespace ReManga {
struct CatalogViewConfig {
  std::string title = "Каталог";
  bool isSearchAvailable = true, isFiltersAvailable = true,
       isApiSwitchAvailable = true;
  std::vector<Tag> filters;
};
class CatalogViewModel : public BaseViewModel {
public:
  using Models = std::vector<std::shared_ptr<MangaCellViewModel>>;
  explicit CatalogViewModel(std::shared_ptr<Services> services,
                            CatalogViewConfig config = {});
  void binding();
  BehaviorRelay<Models> allItems{Models{}}, searchItems{Models{}},
      items{Models{}};
  BehaviorRelay<std::string> searchQuery{std::string{}};
  BehaviorRelay<bool> isSearchAvailable{true}, isFiltersAvailable{true};
  BehaviorRelay<std::vector<Tag>> filters{std::vector<Tag>{}};
  BehaviorRelay<std::vector<ApiMangaIdModel>> sortTypes{
      std::vector<ApiMangaIdModel>{}};
  ApiMangaIdModel sortType;
  std::function<void(const Manga &)> navigateToDetails;
  std::function<void()> navigateToFilters;
  void loadNext();
  void setSortType(ApiMangaIdModel);
  void showDetails(const std::shared_ptr<MangaCellViewModel> &);
  void showFilters();
  void resetVM();
  bool loading() const { return isLoading; }

private:
  ReMangaApi api;
  int page = 1;
  bool isLoading = false, hasNext = true;
  size_t fetchGeneration = 0, searchGeneration = 0, filterGeneration = 0;
  size_t session = 0;
  bool loadingBookmarks = false;
  std::optional<std::vector<ApiMangaBookmarkModel>> bookmarkTypes;
  void updateBookmarks();
  void publishItems();
  void fetchItems();
  void fetchSearchItems();
};
} // namespace ReManga
