#pragma once
#include "Base/BaseViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionSectionModel.h"
#include "Screens/MangaDetails/Cells/MangaDetailsCommentCell/MangaDetailsCommentViewModel.h"
namespace ReManga {
class MangaReaderCommentsViewModel : public BaseViewModel {
public:
  explicit MangaReaderCommentsViewModel(
      BehaviorRelay<std::vector<std::shared_ptr<MangaDetailsCommentViewModel>>>
          source)
      : commentVMs(std::move(source)) {
    title.accept("Коментарии");
  }
  BehaviorRelay<std::vector<std::shared_ptr<MangaDetailsCommentViewModel>>>
      commentVMs;
  BehaviorRelay<std::string> commentText{std::string{}};
  BehaviorRelay<std::vector<std::shared_ptr<MvvmCollectionSectionModel>>> items{
      std::vector<std::shared_ptr<MvvmCollectionSectionModel>>{}};
  void binding();
  void reload();
};
} // namespace ReManga
