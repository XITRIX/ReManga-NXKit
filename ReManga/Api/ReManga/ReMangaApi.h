#pragma once
#include "Api/Models/ApiMangaIdModel.h"
#include "services/Services.hpp"
namespace ReManga {
// Transport/storage are injected; no Apple framework is required by this API.
class ReMangaApi {
public:
  explicit ReMangaApi(std::shared_ptr<Services> services)
      : services(std::move(services)) {}
  ApiMangaIdModel defaultSortingType() const {
    return {"score", "По популярности"};
  }
  std::vector<ApiMangaIdModel> fetchSortingTypes() const;
  auto profile() const { return services->account; }
  size_t accountGeneration() const { return services->accountGeneration(); }
  void fetchBookmarkTypes(Completion<std::vector<ApiMangaBookmarkModel>> done) {
    services->fetchBookmarkTypes(std::move(done));
  }
  void fetchCatalog(int page, std::vector<Tag> filters, ApiMangaIdModel sorting,
                    Completion<CatalogPage> completion);
  void fetchSearch(std::string query, int page, ApiMangaIdModel sorting,
                   Completion<CatalogPage> completion);
  void showAuthScreen(const std::shared_ptr<NXKit::UIViewController> &from);

private:
  std::shared_ptr<Services> services;
};
} // namespace ReManga
