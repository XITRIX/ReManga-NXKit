#pragma once
#include "Api/ReManga/ReMangaApi.h"
#include "Base/BaseViewModel.h"
#include "Cells/DetailsHeaderCap/DetailsHeaderCapViewModel.h"
#include "Cells/MangaDetailsChapterCell/MangaDetailsChapterViewModel.h"
#include "Cells/MangaDetailsChaptersMenuCell/MangaDetailsChaptersMenuViewModel.h"
#include "Cells/MangaDetailsCommentCell/MangaDetailsCommentViewModel.h"
#include "Cells/MangaDetailsDescriptionTextCell/MangaDetailsDescriptionTextViewModel.h"
#include "Cells/MangaDetailsInsetCell/MangaDetailsInsetViewModel.h"
#include "Cells/MangaDetailsMakeCommentCell/MangaDetailsMakeCommentViewModel.h"
#include "Cells/MangaDetailsSelectorCell/MangaDetailsSelectorViewModel.h"
#include "Cells/MangaDetailsTagsCell/MangaDetailsTagsViewModel.h"
#include "Cells/MangaDetailsTitleSimilarsCell/MangaDetailsTitleSimilarsViewModel.h"
#include "Cells/MangaDetailsTranslatorCell/MangaDetailsTranslatorViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionSectionModel.h"
namespace ReManga {
class MangaDetailsViewModel : public BaseViewModel {
public:
  MangaDetailsViewModel(Manga, std::shared_ptr<Services>);
  Manga manga;
  std::shared_ptr<Services> services;
  BehaviorRelay<std::string> image{std::string{}}, detail{std::string{}};
  BehaviorRelay<std::vector<std::shared_ptr<MvvmCollectionSectionModel>>> items{
      std::vector<std::shared_ptr<MvvmCollectionSectionModel>>{}};
  BehaviorRelay<bool> isChaptersFetchingDone{false};
  BehaviorRelay<std::vector<ApiMangaBookmarkModel>> bookmarks{std::vector<ApiMangaBookmarkModel>{}};
  BehaviorRelay<std::string> currentBookmark{std::string{}};
  std::function<void(std::string)> showBookmarkError;
  std::vector<std::shared_ptr<MangaDetailsChapterViewModel>> chapters;
  std::vector<std::shared_ptr<MangaDetailsTranslatorViewModel>> translators;
  std::vector<NXKit::IndexPath> selectedItems;
  std::vector<std::shared_ptr<MangaDetailsCommentViewModel>> comments;
  std::shared_ptr<MangaDetailsMakeCommentViewModel> makeCommentVM =
      std::make_shared<MangaDetailsMakeCommentViewModel>();
  std::shared_ptr<MangaDetailsInsetViewModel> insetVM =
      std::make_shared<MangaDetailsInsetViewModel>();
  std::shared_ptr<DetailsHeaderCapViewModel> statusVM =
      std::make_shared<DetailsHeaderCapViewModel>();
  std::shared_ptr<MangaDetailsDescriptionTextViewModel> descriptionVM =
      std::make_shared<MangaDetailsDescriptionTextViewModel>();
  std::shared_ptr<MangaDetailsSelectorViewModel> selectorVM =
      std::make_shared<MangaDetailsSelectorViewModel>();
  std::shared_ptr<MangaDetailsTagsViewModel> tagsVM =
      std::make_shared<MangaDetailsTagsViewModel>();
  std::shared_ptr<MangaDetailsChaptersMenuViewModel> chaptersMenuVM =
      std::make_shared<MangaDetailsChaptersMenuViewModel>();
  std::shared_ptr<MangaDetailsTitleSimilarsViewModel> similarsVM;
  std::function<void(Manga)> navigateToDetails;
  std::function<void(Tag)> tagSelected;
  std::function<void(const Manga &, std::vector<Chapter>, size_t, bool, size_t)>
      navigateToReader;
  std::function<void()> selectAll;
  void binding();
  void loadDetails();
  void refresh();
  void bottomReached();
  void itemSelected(const std::shared_ptr<MvvmViewModel> &);
  void continueReading();
  void selectBookmark(const ApiMangaBookmarkModel &,
                      std::function<void(std::string)> onError = {});
  bool shouldSelectModel(const std::shared_ptr<MvvmViewModel> &) const;

private:
  bool detailsReady = false, similarsReady = false;
  bool bookmarkUpdatePending = false;
  void finishDetails();
  bool commentsIsLoading = false, isCommentsFetchingDone = false;
  int commentsPage = 1;
  void loadNextComments();
  void loadChapters(int page);
  void downloadSelected();
  size_t generation = 0;
};
} // namespace ReManga
