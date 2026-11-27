#pragma once
#include "Base/BaseViewModel.h"
#include "Cells/DownloadsMangaCell/DownloadsMangaViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewDataSource.h"
namespace ReManga {
class DownloadsViewModel : public BaseViewModel {
public:
  explicit DownloadsViewModel(std::shared_ptr<Services> services)
      : services(std::move(services)) {
    title.accept("Загрузки");
  }
  BehaviorRelay<std::vector<std::shared_ptr<MvvmCollectionSectionModel>>> items{
      std::vector<std::shared_ptr<MvvmCollectionSectionModel>>{}};
  std::function<void(const Manga &)> navigateToDetails;
  std::function<void(const Reading &)> continueReading;
  void deleteModel(const std::shared_ptr<MvvmViewModel> &);
  void reload();
  void itemSelected(const std::shared_ptr<MvvmViewModel> &);

private:
  std::shared_ptr<Services> services;
};
} // namespace ReManga
