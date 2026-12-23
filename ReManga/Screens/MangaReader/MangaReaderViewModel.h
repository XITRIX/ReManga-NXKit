#pragma once
#include "Base/BaseViewModel.h"
#include "Cells/MangaReaderLoadNextCell/MangaReaderLoadNextViewModel.h"
#include "Cells/MangaReaderPageCell/MangaReaderPageViewModel.h"
#include "Screens/MangaDetails/Cells/MangaDetailsCommentCell/MangaDetailsCommentViewModel.h"
namespace ReManga {
class MangaReaderViewModel : public BaseViewModel {
public:
  MangaReaderViewModel(std::shared_ptr<Services>, Manga, std::vector<Chapter>,
                       size_t current, bool offline = false, size_t resume = 0);
  std::shared_ptr<Services> services;
  Manga manga;
  std::vector<Chapter> chapters;
  bool offline;
  bool chapterUnavailable = true;
  size_t resumePage = 0;
  BehaviorRelay<int> currentChapter{-1};
  BehaviorRelay<std::vector<std::shared_ptr<MvvmViewModel>>> pages{
      std::vector<std::shared_ptr<MvvmViewModel>>{}};
  BehaviorRelay<int> commentsCount{0};
  BehaviorRelay<bool> previousActionAvailable{false},
      nextActionAvailable{false};
  BehaviorRelay<std::string> chapterName{std::string{}};
  BehaviorRelay<std::vector<std::shared_ptr<MangaDetailsCommentViewModel>>>
      commentsVM{std::vector<std::shared_ptr<MangaDetailsCommentViewModel>>{}};
  std::shared_ptr<MangaReaderLoadNextViewModel> mangaNextLoaderVM =
      std::make_shared<MangaReaderLoadNextViewModel>();
  std::function<void()> dismiss, showComments;
  std::function<void(const std::string &)> chapterPurchased;
  void binding();
  void gotoPreviousChapter();
  void gotoNextChapter();
  void loadPages();
  void rememberPage(size_t);

private:
  size_t generation = 0;
  void loadComments(int page, size_t ticket);
};
} // namespace ReManga
