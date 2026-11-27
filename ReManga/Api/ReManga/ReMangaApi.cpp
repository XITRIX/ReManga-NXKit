#include "ReMangaApi.h"
namespace ReManga {
std::vector<ApiMangaIdModel> ReMangaApi::fetchSortingTypes() const {
  return {{"id", "По новизне"},
          {"chapter_date", "По последним обновлениям"},
          {"score", "По популярности"},
          {"rating", "По рейтингу"},
          {"votes", "По лайкам"},
          {"views", "По просмотрам"},
          {"count_chapters", "По кол-ву глав"},
          {"random", "Мне повезет"}};
}
void ReMangaApi::fetchCatalog(int page, std::vector<Tag> filters,
                              ApiMangaIdModel sorting,
                              Completion<CatalogPage> completion) {
  services->catalog(page, "", sorting.id, std::move(filters),
                    std::move(completion));
}
void ReMangaApi::fetchSearch(std::string query, int page,
                             ApiMangaIdModel sorting,
                             Completion<CatalogPage> completion) {
  services->catalog(page, std::move(query), sorting.id, {},
                    std::move(completion));
}
} // namespace ReManga
