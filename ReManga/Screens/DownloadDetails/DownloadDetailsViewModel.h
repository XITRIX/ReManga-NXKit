#pragma once
#include "Base/BaseViewModel.h"
#include "Cells/DownloadDetailsChapterCell/DownloadDetailsChapterViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionSectionModel.h"
#include "services/Services.hpp"
namespace ReManga {
class DownloadDetailsViewModel : public BaseViewModel {
public:
  DownloadDetailsViewModel(Manga m, std::shared_ptr<Services> s)
      : manga(std::move(m)), services(std::move(s)) {
    title.accept(manga.title);
  }
  Manga manga;
  std::shared_ptr<Services> services;
  BehaviorRelay<std::vector<std::shared_ptr<MvvmCollectionSectionModel>>> items{
      std::vector<std::shared_ptr<MvvmCollectionSectionModel>>{}};
  std::vector<std::shared_ptr<DownloadDetailsChapterViewModel>> allChapters;
  std::function<void(const Manga &, std::vector<Chapter>, size_t)>
      navigateToReader;
  void reload();
  bool canSelectItem(const std::shared_ptr<MvvmViewModel> &) const;
  void itemSelected(const std::shared_ptr<MvvmViewModel> &);
  void deleteModel(const std::shared_ptr<MvvmViewModel> &);
};
} // namespace ReManga
