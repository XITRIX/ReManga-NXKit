#pragma once
#include "Base/BaseViewModel.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewDataSource.h"
#include "Screens/History/Cells/HistoryMangaItemViewModel/HistoryMangaItemViewModel.h"
namespace ReManga {
class MangaDetailsViewModel;
class HistoryViewModel : public BaseViewModel {
public:
  explicit HistoryViewModel(std::shared_ptr<Services> services)
      : services(std::move(services)) {
    title.accept("История");
  }
  BehaviorRelay<std::vector<std::shared_ptr<MvvmCollectionSectionModel>>>
      sections{std::vector<std::shared_ptr<MvvmCollectionSectionModel>>{}};
  std::function<void(const Manga &)> navigateToDetails;
  std::function<void(const Reading &)> continueReading;
  std::shared_ptr<MangaDetailsViewModel> pendingDetails;
  std::weak_ptr<HistoryMangaItemViewModel> activeContinueItem;
  void finishContinue() {
    if (auto item = activeContinueItem.lock())
      item->continueButtonLoading.accept(false);
    activeContinueItem.reset();
    pendingDetails.reset();
  }
  void deleteModel(const std::shared_ptr<MvvmViewModel> &);
  void reload();
  void itemSelected(const std::shared_ptr<MvvmViewModel> &);

private:
  std::shared_ptr<Services> services;
};
} // namespace ReManga
