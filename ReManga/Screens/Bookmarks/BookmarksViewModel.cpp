#include "BookmarksViewModel.h"
#include <algorithm>
#include <set>

namespace ReManga {
BookmarksViewModel::BookmarksViewModel(std::shared_ptr<Services> service)
    : services(std::move(service)) {
  title.accept("Закладки");
  state.accept({ViewModelState::Kind::loading});
}

void BookmarksViewModel::binding() {
  auto weak = std::weak_ptr<BookmarksViewModel>(
      std::static_pointer_cast<BookmarksViewModel>(shared_from_this()));
  disposeBag.push_back(selectedBookmarkType.bind([weak](const auto &) {
    if (auto self = weak.lock())
      self->publishItems();
  }));
}

void BookmarksViewModel::reload() {
  const auto ticket = ++generation;
  auto weak = std::weak_ptr<BookmarksViewModel>(
      std::static_pointer_cast<BookmarksViewModel>(shared_from_this()));
  services->fetchBookmarks([weak, ticket](auto result) {
    auto self = weak.lock();
    if (!self || ticket != self->generation)
      return;
    if (!result) {
      self->allItems.clear();
      self->publishItems();
      self->bookmarkTypes.accept({});
      self->state.accept({ViewModelState::Kind::error, std::move(result.error), [weak] {
        if (auto owner = weak.lock())
          owner->reload();
      }});
      return;
    }
    const auto &types = result.value.types;
    std::set<std::string> seenTypes;
    Items models;
    for (auto &entry : result.value.items) {
      auto model = std::make_shared<MangaCellViewModel>(std::move(entry));
      const auto &item = model->model;
      const auto type = std::find_if(types.begin(), types.end(), [&](const auto &candidate) {
        return item.bookmarkType == candidate.id;
      });
      if (type != types.end()) {
        model->bookmark.accept(type->name);
        seenTypes.insert(type->id);
      }
      if (item.bookmarkViewState == 2)
        model->newChapterType.accept(MangaCellViewModel::NewChapterType::free);
      else if (item.bookmarkViewState == 1)
        model->newChapterType.accept(MangaCellViewModel::NewChapterType::paid);
      models.push_back(std::move(model));
    }
    auto available = result.value.types;
    std::erase_if(available, [&](const auto &type) { return !seenTypes.contains(type.id); });
    self->allItems = std::move(models);
    self->bookmarkTypes.accept(available);
    const auto selected = self->selectedBookmarkType.value();
    if (selected && std::find(available.begin(), available.end(), *selected) == available.end())
      self->selectedBookmarkType.accept(std::nullopt);
    else
      self->publishItems();
    self->state.accept({});
  });
}

void BookmarksViewModel::publishItems() {
  const auto &selected = selectedBookmarkType.value();
  Items filtered;
  for (const auto &item : allItems)
    if (!selected || item->model.bookmarkType == selected->id)
      filtered.push_back(item);
  items.accept(std::move(filtered));
}

void BookmarksViewModel::showDetails(const std::shared_ptr<MangaCellViewModel> &item) {
  if (navigateToDetails)
    navigateToDetails(item->model);
}
} // namespace ReManga
