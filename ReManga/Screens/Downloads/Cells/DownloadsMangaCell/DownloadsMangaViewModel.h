#pragma once
#include "Base/BaseViewModel.h"
#include "services/Services.hpp"
namespace ReManga {
class ListViewMangaViewModelProtocol : public MvvmViewModel {
public:
  explicit ListViewMangaViewModelProtocol(std::shared_ptr<Services> services)
      : services(std::move(services)) {}
  BehaviorRelay<std::optional<std::string>> subtitle{
      std::optional<std::string>{}},
      image{std::optional<std::string>{}};
  BehaviorRelay<std::shared_ptr<NXKit::UIImage>> backendImage{nullptr};
  BehaviorRelay<bool> hasContinueButton{false}, continueButtonLoading{false};
  std::function<void()> continueReadingAction;
  void continueReading() {
    if (continueReadingAction && !continueButtonLoading.value())
      continueReadingAction();
  }
  bool canBeSelected() const override { return true; }
  std::string reusableId() const override { return "ListViewMangaCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;

protected:
  std::shared_ptr<Services> services;
};
class DownloadsMangaViewModel : public ListViewMangaViewModelProtocol {
public:
  DownloadsMangaViewModel(std::shared_ptr<Services> services, Manga manga)
      : ListViewMangaViewModelProtocol(services), model(std::move(manga)) {
    title.accept(model.title);
    image.accept(model.cover);
    subtitle.accept(
        "Глав скачано: " +
        std::to_string(services->downloadedChapters(model.id).size()));
  }
  Manga model;
};
} // namespace ReManga
