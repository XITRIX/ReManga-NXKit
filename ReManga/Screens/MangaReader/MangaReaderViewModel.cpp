#include "MangaReaderViewModel.h"
using namespace NXKit;
namespace ReManga {
MangaReaderViewModel::MangaReaderViewModel(std::shared_ptr<Services> s, Manga m,
                                           std::vector<Chapter> c,
                                           size_t current, bool offline,
                                           size_t resume)
    : services(std::move(s)), manga(std::move(m)), chapters(std::move(c)),
      offline(offline), resumePage(resume) {
  if (chapters.empty() || current >= chapters.size())
    throw std::invalid_argument("Reader needs a valid current chapter");
  currentChapter.accept(int(current));
}
void MangaReaderViewModel::binding() {
  auto weak = std::weak_ptr<MangaReaderViewModel>(
      std::static_pointer_cast<MangaReaderViewModel>(shared_from_this()));
  disposeBag.push_back(currentChapter.bind([weak](int index) {
    if (auto self = weak.lock()) {
      if (index < 0 || size_t(index) >= self->chapters.size())
        return;
      self->previousActionAvailable.accept(size_t(index) + 1 <
                                           self->chapters.size());
      self->nextActionAvailable.accept(index > 0);
      self->mangaNextLoaderVM->nextAvailable.accept(index > 0);
      self->chapterName.accept("Глава " + self->chapters[index].number);
      self->loadPages();
    }
  }));
  mangaNextLoaderVM->loadNext = [weak] {
    if (auto self = weak.lock()) {
      if (self->currentChapter.value() > 0)
        self->gotoNextChapter();
      else if (self->dismiss)
        self->dismiss();
    }
  };
}
void MangaReaderViewModel::gotoPreviousChapter() {
  if (previousActionAvailable.value()) {
    resumePage = 0;
    currentChapter.accept(currentChapter.value() + 1);
  }
}
void MangaReaderViewModel::gotoNextChapter() {
  if (nextActionAvailable.value()) {
    resumePage = 0;
    currentChapter.accept(currentChapter.value() - 1);
  }
}
void MangaReaderViewModel::loadPages() {
  const auto ticket = ++generation;
  chapterUnavailable = true;
  state.accept({ViewModelState::Kind::loading});
  pages.accept({});
  commentsVM.accept({});
  commentsCount.accept(0);
  const auto chapter = chapters[currentChapter.value()];
  auto weak = std::weak_ptr<MangaReaderViewModel>(
      std::static_pointer_cast<MangaReaderViewModel>(shared_from_this()));
  if (!offline && !chapter.isAvailable) {
    state.accept({ViewModelState::Kind::error, "Эта глава платная",
                  [weak] {
                    if (auto self = weak.lock())
                      self->loadPages();
                  },
                  ViewModelState::ErrorCode::needPayment});
    return;
  }
  chapterUnavailable = false;
  if (!offline)
    loadComments(1, ticket);
  services->pages(chapter.id, offline, [weak, ticket](auto result) {
    if (auto self = weak.lock(); self && self->generation == ticket) {
      if (!result || result.value.empty()) {
        self->state.accept(
            {ViewModelState::Kind::error,
             result.error.empty() ? "Нет доступных страниц" : result.error,
             [weak] {
               if (auto self = weak.lock())
                 self->loadPages();
             }});
        return;
      }
      std::vector<std::shared_ptr<MvvmViewModel>> models;
      for (const auto &page : result.value)
        models.push_back(
            std::make_shared<MangaReaderPageViewModel>(page, self->services));
      models.push_back(self->mangaNextLoaderVM);
      self->pages.accept(models);
      self->state.accept({});
      self->services->remember(self->manga,
                               self->chapters[self->currentChapter.value()],
                               self->resumePage);
    }
  });
}
void MangaReaderViewModel::loadComments(int page, size_t ticket) {
  auto weak = std::weak_ptr<MangaReaderViewModel>(
      std::static_pointer_cast<MangaReaderViewModel>(shared_from_this()));
  services->comments(
      chapters[currentChapter.value()].id, true,
      [weak, page, ticket](auto r) {
        if (auto self = weak.lock(); self && self->generation == ticket && r) {
          auto comments = self->commentsVM.value();
          int count = self->commentsCount.value();
          for (const auto &model : r.value) {
            comments.push_back(std::make_shared<MangaDetailsCommentViewModel>(
                model, self->services));
            count += 1 + model.childrenCount;
          }
          self->commentsVM.accept(comments);
          self->commentsCount.accept(count);
          if (r.value.size() == 20)
            self->loadComments(page + 1, ticket);
        }
      },
      page, 20);
}
void MangaReaderViewModel::rememberPage(size_t page) {
  services->remember(manga, chapters[currentChapter.value()], page);
}
} // namespace ReManga
