#include "CatalogViewModel.h"
#include "Utils/Properties.h"
#include <DispatchQueue.h>
#include <algorithm>
using namespace NXKit;
namespace ReManga {
CatalogViewModel::CatalogViewModel(std::shared_ptr<Services> services,
                                   CatalogViewConfig config)
    : api(std::move(services)) {
  title.accept(config.title);
  isSearchAvailable.accept(config.isSearchAvailable);
  isFiltersAvailable.accept(config.isFiltersAvailable);
  filters.accept(config.filters);
  sortType = api.defaultSortingType();
  state.accept({ViewModelState::Kind::loading});
}
void CatalogViewModel::binding() {
  auto weak = std::weak_ptr<CatalogViewModel>(
      std::static_pointer_cast<CatalogViewModel>(shared_from_this()));
  disposeBag.push_back(searchQuery.bind([weak](const auto &) {
    if (auto self = weak.lock())
      self->fetchSearchItems();
  }));
  disposeBag.push_back(filters.bind(
      [weak](const auto &) {
        if (auto self = weak.lock()) {
          const auto token = ++self->filterGeneration;
          DispatchQueue::main()->asyncAfter(1, [weak, token] {
            if (auto self = weak.lock();
                self && self->filterGeneration == token)
              self->resetVM();
          });
        }
      },
      false));
  disposeBag.push_back(Properties::shared().backendKey.bind(
      [weak](const auto &) {
        if (auto self = weak.lock()) {
          ++self->searchGeneration;
          self->searchItems.accept({});
          self->resetVM();
        }
      },
      false));
  session = api.accountGeneration();
  disposeBag.push_back(api.profile().bind([weak](const auto &) {
    if (auto self = weak.lock()) {
      // Restoring a profile for the token already used by this page only
      // supplies the user ID needed to resolve bookmark labels.
      if (self->session == self->api.accountGeneration()) {
        self->updateBookmarks();
        return;
      }
      self->session = self->api.accountGeneration();
      self->bookmarkTypes.reset();
      self->loadingBookmarks = false;
      ++self->searchGeneration;
      self->searchItems.accept({});
      self->resetVM();
      if (!self->searchQuery.value().empty())
        self->fetchSearchItems();
    }
  }, false));
  resetVM();
}
void CatalogViewModel::updateBookmarks() {
  if (!api.profile().value() || loadingBookmarks)
    return;
  bool needsTypes = false;
  for (const auto *models : {&allItems.value(), &searchItems.value()}) {
    for (const auto &cell : *models) {
      auto &manga = cell->model;
      if (manga.bookmarkType.empty() || !manga.bookmarkName.empty())
        continue;
      if (!bookmarkTypes) {
        needsTypes = true;
        break;
      }
      const auto type = std::find_if(bookmarkTypes->begin(), bookmarkTypes->end(),
          [&](const auto &t) { return t.id == manga.bookmarkType || t.name == manga.bookmarkType; });
      if (type != bookmarkTypes->end()) {
        manga.bookmarkName = type->name;
        cell->bookmark.accept(type->name);
      }
    }
  }
  if (!needsTypes)
    return;
  loadingBookmarks = true;
  auto weak = std::weak_ptr<CatalogViewModel>(
      std::static_pointer_cast<CatalogViewModel>(shared_from_this()));
  api.fetchBookmarkTypes([weak, generation = session](auto result) {
    if (auto self = weak.lock(); self && self->session == generation) {
      self->loadingBookmarks = false;
      if (result) {
        self->bookmarkTypes = std::move(result.value);
        self->updateBookmarks();
      }
    }
  });
}
void CatalogViewModel::publishItems() {
  updateBookmarks();
  items.accept(searchQuery.value().empty() ? allItems.value()
                                           : searchItems.value());
}
void CatalogViewModel::resetVM() {
  if (Properties::shared().backendKey.value() != "remanga") {
    ++fetchGeneration;
    isLoading = false;
    allItems.accept({});
    searchItems.accept({});
    items.accept({});
    state.accept(
        {ViewModelState::Kind::error,
         Properties::backendTitle(Properties::shared().backendKey.value()) +
             ": адаптер API ещё не перенесён"});
    return;
  }
  ++fetchGeneration;
  isLoading = false;
  hasNext = true;
  page = 1;
  state.accept({ViewModelState::Kind::loading});
  allItems.accept({});
  publishItems();
  sortTypes.accept({});
  sortTypes.accept(api.fetchSortingTypes());
  loadNext();
}
void CatalogViewModel::loadNext() {
  if (!searchQuery.value().empty() || isLoading || !hasNext)
    return;
  isLoading = true;
  fetchItems();
}
void CatalogViewModel::fetchItems() {
  const auto generation = fetchGeneration;
  auto weak = std::weak_ptr<CatalogViewModel>(
      std::static_pointer_cast<CatalogViewModel>(shared_from_this()));
  api.fetchCatalog(
      page, filters.value(), sortType, [weak, generation](auto result) {
        if (auto self = weak.lock();
            self && self->fetchGeneration == generation) {
          self->isLoading = false;
          if (!result) {
            self->state.accept(
                {ViewModelState::Kind::error, result.error, [weak] {
                   if (auto self = weak.lock())
                     self->loadNext();
                 }});
            return;
          }
          ++self->page;
          self->hasNext = result.value.hasNext;
          auto models = self->allItems.value();
          for (const auto &item : result.value.items)
            models.push_back(std::make_shared<MangaCellViewModel>(item));
          self->allItems.accept(std::move(models));
          self->publishItems();
          self->state.accept({});
        }
      });
}
void CatalogViewModel::fetchSearchItems() {
  if (Properties::shared().backendKey.value() != "remanga") {
    resetVM();
    return;
  }
  const auto generation = ++searchGeneration;
  auto weak = std::weak_ptr<CatalogViewModel>(
      std::static_pointer_cast<CatalogViewModel>(shared_from_this()));
  if (searchQuery.value().empty()) {
    searchItems.accept({});
    publishItems();
    return;
  }
  api.fetchSearch(
      searchQuery.value(), 1, sortType, [weak, generation](auto result) {
        if (auto self = weak.lock();
            self && self->searchGeneration == generation) {
          if (!result) {
            self->state.accept(
                {ViewModelState::Kind::error, result.error, [weak] {
                   if (auto self = weak.lock())
                     self->fetchSearchItems();
                 }});
            return;
          }
          Models models;
          for (const auto &item : result.value.items)
            models.push_back(std::make_shared<MangaCellViewModel>(item));
          self->searchItems.accept(std::move(models));
          self->publishItems();
          self->state.accept({});
        }
      });
}
void CatalogViewModel::setSortType(ApiMangaIdModel sort) {
  sortType = std::move(sort);
  resetVM();
}
void CatalogViewModel::showDetails(
    const std::shared_ptr<MangaCellViewModel> &model) {
  if (navigateToDetails)
    navigateToDetails(model->model);
}
void CatalogViewModel::showFilters() {
  if (navigateToFilters)
    navigateToFilters();
}
} // namespace ReManga
