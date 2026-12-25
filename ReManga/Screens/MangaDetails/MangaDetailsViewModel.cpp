#include "MangaDetailsViewModel.h"
#include "Cells/MangaDetailsHeaderCell/MangaDetailsHeaderViewModel.h"
#include "Cells/MangaDetailsLoadingPlaceholderCell/MangaDetailsLoadingPlaceholderViewModel.h"
#include "Utils/Extensions/KMBFormatter.h"
#include "Utils/Extensions/String+Extensions.h"
#include <algorithm>
using namespace NXKit;
namespace ReManga {
MangaDetailsViewModel::MangaDetailsViewModel(Manga m,
                                             std::shared_ptr<Services> s)
    : manga(std::move(m)), services(std::move(s)),
      similarsVM(
          std::make_shared<MangaDetailsTitleSimilarsViewModel>(services)) {
  title.accept(manga.title);
}
void MangaDetailsViewModel::binding() {
  auto weak = std::weak_ptr<MangaDetailsViewModel>(
      std::static_pointer_cast<MangaDetailsViewModel>(shared_from_this()));
  disposeBag.push_back(selectorVM->selected.bind([weak](int) {
    if (auto self = weak.lock())
      self->refresh();
  }));
  disposeBag.push_back(chaptersMenuVM->downloadState.bind([weak](bool) {
    if (auto self = weak.lock()) {
      self->selectedItems.clear();
      self->refresh();
    }
  }));
  disposeBag.push_back(chaptersMenuVM->chaptersReverted.bind([weak](bool) {
    if (auto self = weak.lock())
      self->refresh();
  }));
  chaptersMenuVM->selectAll = [weak] {
    if (auto self = weak.lock(); self && self->selectAll)
      self->selectAll();
  };
  chaptersMenuVM->downloadSelected = [weak] {
    if (auto self = weak.lock())
      self->downloadSelected();
  };
  tagsVM->tagSelected = [weak](Tag tag) {
    if (auto self = weak.lock(); self && self->tagSelected)
      self->tagSelected(tag);
  };
  similarsVM->selected = [weak](Manga m) {
    if (auto self = weak.lock(); self && self->navigateToDetails)
      self->navigateToDetails(m);
  };
  disposeBag.push_back(services->account.bind(
      [weak, user = services->account.value() ? services->account.value()->id : std::string{}]
      (const auto &account) mutable {
        const auto id = account ? account->id : std::string{};
        if (id == user)
          return;
        user = id;
        if (auto self = weak.lock()) {
          self->bookmarks.accept({});
          self->currentBookmark.accept({});
          self->loadDetails();
        }
      }, false));
  loadDetails();
}
void MangaDetailsViewModel::loadDetails() {
  const auto ticket = ++generation;
  detailsReady = false;
  similarsReady = false;
  state.accept({ViewModelState::Kind::loading});
  items.accept({});
  auto weak = std::weak_ptr<MangaDetailsViewModel>(
      std::static_pointer_cast<MangaDetailsViewModel>(shared_from_this()));
  services->details(manga, [weak, ticket](auto result) {
    auto self = weak.lock();
    if (!self || ticket != self->generation)
      return;
    if (!result) {
      self->state.accept({ViewModelState::Kind::error, result.error, [weak] {
                            if (auto self = weak.lock())
                              self->loadDetails();
                          }});
      return;
    }
    self->manga = result.value;
    self->currentBookmark.accept(self->manga.bookmarkType);
    if (self->services->account.value())
      self->services->fetchBookmarkTypes([weak, ticket](auto types) {
        if (auto owner = weak.lock(); owner && ticket == owner->generation && types)
          owner->bookmarks.accept(std::move(types.value));
      });
    self->title.accept(result.value.title);
    self->image.accept(result.value.cover);
    self->detail.accept(result.value.detailsSubtitle);
    self->chapters.clear();
    self->isChaptersFetchingDone.accept(false);
    if (self->manga.branches.empty())
      self->isChaptersFetchingDone.accept(true);
    else
      self->loadChapters(1);
    self->services->similarTitles(self->manga.slug, [weak, ticket](auto r) {
      if (auto self = weak.lock(); self && ticket == self->generation) {
        if (!r) {
          self->state.accept({ViewModelState::Kind::error, r.error, [weak] {
                                if (auto self = weak.lock())
                                  self->loadDetails();
                              }});
          return;
        }
        self->similarsVM->similars.accept(r.value);
        self->similarsReady = true;
        self->finishDetails();
      }
    });
    auto format = [](const std::string &value) {
      try {
        return kmbFormatted(std::stod(value));
      } catch (...) {
        return value;
      }
    };
    self->statusVM->rating.accept(self->manga.rating);
    self->statusVM->likes.accept(format(self->manga.likes));
    self->statusVM->sees.accept(format(self->manga.sees));
    self->statusVM->bookmarks.accept(format(self->manga.bookmarkCount));
    self->descriptionVM->text.accept(htmlToAttributedString(
        self->manga.descriptionHTML.empty() ? self->manga.description
                                            : self->manga.descriptionHTML));
    self->tagsVM->tags.accept(self->manga.tags);
    self->translators.clear();
    for (const auto &translator : self->manga.translators)
      self->translators.push_back(
          std::make_shared<MangaDetailsTranslatorViewModel>(translator,
                                                            self->services));
    self->detailsReady = true;
    self->comments.clear();
    self->commentsPage = 1;
    self->isCommentsFetchingDone = false;
    self->commentsIsLoading = false;
    self->loadNextComments();
    self->finishDetails();
  });
}
void MangaDetailsViewModel::selectBookmark(const ApiMangaBookmarkModel &bookmark,
                                          std::function<void(std::string)> onError) {
  if (bookmarkUpdatePending)
    return;
  bookmarkUpdatePending = true;
  const std::optional<std::string> type = currentBookmark.value() == bookmark.id
      ? std::nullopt : std::optional{bookmark.id};
  auto weak = std::weak_ptr<MangaDetailsViewModel>(
      std::static_pointer_cast<MangaDetailsViewModel>(shared_from_this()));
  if (!onError)
    onError = showBookmarkError;
  services->setBookmark(manga.id, type, [weak, type, onError = std::move(onError)](auto result) {
    if (auto self = weak.lock()) {
      self->bookmarkUpdatePending = false;
      if (result) {
        self->manga.bookmarkType = type.value_or("");
        self->currentBookmark.accept(self->manga.bookmarkType);
      } else if (onError) {
        onError(std::move(result.error));
      }
    }
  });
}
void MangaDetailsViewModel::finishDetails() {
  if (!detailsReady || !similarsReady || !isChaptersFetchingDone.value() ||
      state.value().kind == ViewModelState::Kind::error)
    return;
  state.accept({});
  refresh();
}
void MangaDetailsViewModel::loadChapters(int page) {
  if (manga.branches.empty())
    return;
  const auto ticket = generation;
  auto weak = std::weak_ptr<MangaDetailsViewModel>(
      std::static_pointer_cast<MangaDetailsViewModel>(shared_from_this()));
  services->chapters(
      manga.branches.front().id, page, [weak, page, ticket](auto r) {
        if (auto self = weak.lock(); self && ticket == self->generation) {
          if (!r) {
            self->state.accept({ViewModelState::Kind::error, r.error, [weak] {
                                  if (auto self = weak.lock())
                                    self->loadDetails();
                                }});
            return;
          }
          for (const auto &model : r.value.items) {
            auto vm = std::make_shared<MangaDetailsChapterViewModel>();
            vm->prepare(model);
            if (self->services->isDownloaded(model.id))
              vm->loadingProgress.accept(1);
            self->chapters.push_back(vm);
          }
          if (r.value.hasNext)
            self->loadChapters(page + 1);
          else {
            self->isChaptersFetchingDone.accept(true);
            self->finishDetails();
          }
          if (self->selectorVM->selected.value() == 1)
            self->refresh();
        }
      });
}
void MangaDetailsViewModel::refresh() {
  if (state.value().kind == ViewModelState::Kind::loading)
    return;
  using Section = MvvmCollectionSectionModel;
  auto make = [](std::string id, bool separators = false) {
    auto s = std::make_shared<Section>();
    s->id = std::move(id);
    s->showsSeparators = separators;
    s->backgroundColor = UIColor::clear;
    return s;
  };
  auto inset = make("inset");
  inset->items = {insetVM};
  auto header = make("header");
  header->items = {statusVM};
  if (!chaptersMenuVM->downloadState.value())
    header->items.push_back(selectorVM);
  std::vector<std::shared_ptr<Section>> sections = {inset, header};
  auto body = make("description");
  auto addHeader = [&](const std::string &text) {
    auto vm = std::make_shared<MangaDetailsHeaderViewModel>();
    vm->title.accept(text);
    body->items.push_back(vm);
  };
  switch (selectorVM->selected.value()) {
  case 0:
    if (descriptionVM->text.value() &&
        !descriptionVM->text.value()->string().empty())
      body->items.push_back(descriptionVM);
    if (!tagsVM->tags.value().empty()) {
      addHeader("Теги");
      body->items.push_back(tagsVM);
    }
    if (!translators.empty()) {
      addHeader("Переводчики");
      for (auto vm : translators)
        body->items.push_back(vm);
    }
    if (!similarsVM->similars.value().empty()) {
      addHeader("Похожее");
      body->items.push_back(similarsVM);
    }
    break;
  case 1:
    body->id = "chapters";
    body->showsSeparators = true;
    body->items.push_back(chaptersMenuVM);
    if (chaptersMenuVM->chaptersReverted.value()) {
      for (auto i = chapters.rbegin(); i != chapters.rend(); ++i)
        body->items.push_back(*i);
    } else
      for (auto vm : chapters)
        body->items.push_back(vm);
    if (!isChaptersFetchingDone.value()) {
      auto loader = std::make_shared<MangaDetailsLoadingPlaceholderViewModel>();
      loader->isCompact.accept(true);
      body->items.push_back(loader);
    }
    break;
  case 2:
    body->id = "comments";
    if (!comments.empty() || commentsIsLoading) {
      body->items.push_back(makeCommentVM);
      for (auto vm : comments)
        for (auto child : vm->allExpandedChildren())
          body->items.push_back(child);
      if (!isCommentsFetchingDone) {
        auto loader =
            std::make_shared<MangaDetailsLoadingPlaceholderViewModel>();
        loader->isCompact.accept(true);
        body->items.push_back(loader);
      }
    } else {
      addHeader(isCommentsFetchingDone ? "Нет комментариев"
                                       : "Не удалось загрузить комментарии");
    }
    break;
  }
  sections.push_back(body);
  items.accept(sections);
}
void MangaDetailsViewModel::bottomReached() {
  if (selectorVM->selected.value() == 2)
    loadNextComments();
}
void MangaDetailsViewModel::loadNextComments() {
  if (commentsIsLoading || isCommentsFetchingDone || manga.id.empty())
    return;
  commentsIsLoading = true;
  const auto ticket = generation;
  auto weak = std::weak_ptr<MangaDetailsViewModel>(
      std::static_pointer_cast<MangaDetailsViewModel>(shared_from_this()));
  services->comments(
      manga.id, false,
      [weak, ticket](auto r) {
        if (auto self = weak.lock(); self && ticket == self->generation) {
          self->commentsIsLoading = false;
          if (r) {
            ++self->commentsPage;
            self->isCommentsFetchingDone = r.value.size() < 20;
            for (const auto &model : r.value) {
              auto vm = std::make_shared<MangaDetailsCommentViewModel>(
                  model, self->services);
              vm->expandedChanged = [weak] {
                if (auto self = weak.lock())
                  self->refresh();
              };
              self->comments.push_back(vm);
            }
          }
          if (self->selectorVM->selected.value() == 2)
            self->refresh();
        }
      },
      commentsPage, 20);
}

bool MangaDetailsViewModel::shouldSelectModel(
    const std::shared_ptr<MvvmViewModel> &vm) const {
  const auto chapter = std::dynamic_pointer_cast<MangaDetailsChapterViewModel>(vm);
  if (!chapter)
    return false;
  if (!chaptersMenuVM->downloadState.value())
    return bool(navigateToReader);
  return !chapter->loadingProgress.value().has_value() &&
         chapter->unlocked.value() != false;
}
void MangaDetailsViewModel::itemSelected(
    const std::shared_ptr<MvvmViewModel> &vm) {
  auto chapter = std::dynamic_pointer_cast<MangaDetailsChapterViewModel>(vm);
  if (!chapter || chaptersMenuVM->downloadState.value() || !navigateToReader)
    return;
  std::vector<Chapter> models;
  size_t index = 0;
  for (const auto &item : chapters) {
    if (item == chapter)
      index = models.size();
    models.push_back(item->model);
  }
  navigateToReader(manga, models, index, false, 0);
}
void MangaDetailsViewModel::continueReading() {
  if (!isChaptersFetchingDone.value() || chapters.empty() || !navigateToReader)
    return;
  std::vector<Chapter> models;
  for (auto vm : chapters)
    models.push_back(vm->model);
  size_t index = 0, page = 0;
  if (auto reading = services->reading(manga.id)) {
    page = reading->page;
    for (size_t i = 0; i < models.size(); ++i)
      if (models[i].id == reading->chapter.id)
        index = i;
  }
  navigateToReader(manga, models, index, false, page);
}
void MangaDetailsViewModel::downloadSelected() {
  for (auto path : selectedItems) {
    const auto sections = items.value();
    if (path.section() < 0 || size_t(path.section()) >= sections.size())
      continue;
    const auto &row = sections[path.section()]->items;
    if (path.item() < 0 || size_t(path.item()) >= row.size())
      continue;
    auto vm = std::dynamic_pointer_cast<MangaDetailsChapterViewModel>(
        row[path.item()]);
    if (!vm)
      continue;
    vm->loadingProgress.accept(0);
    std::weak_ptr<MangaDetailsChapterViewModel> weak = vm;
    services->download(
        manga, vm->model,
        [weak](size_t done, size_t count) {
          if (auto vm = weak.lock())
            vm->loadingProgress.accept(count ? NXFloat(done) / count : 0);
        },
        [weak](auto result) {
          if (auto vm = weak.lock())
            vm->loadingProgress.accept(result ? std::optional<NXFloat>{1}
                                              : std::optional<NXFloat>{});
        });
  }
}
} // namespace ReManga
