#pragma once
#include "Screens/Downloads/Cells/DownloadsMangaCell/DownloadsMangaViewModel.h"
namespace ReManga {
class HistoryMangaItemViewModel : public ListViewMangaViewModelProtocol {
public:
  HistoryMangaItemViewModel(std::shared_ptr<Services> services, Reading reading)
      : ListViewMangaViewModelProtocol(services), model(std::move(reading)) {
    title.accept(model.manga.title);
    image.accept(model.manga.cover);
    subtitle.accept("Том " +
                    (model.chapter.tome.empty() ? "0" : model.chapter.tome) +
                    " - Глава " + model.chapter.number);
    hasContinueButton.accept(true);
    auto logo = NXKit::UIImage::fromRes("icons/remanga.png", 2);
    if (logo)
      logo->setRenderModeAsTemplate(true);
    backendImage.accept(logo);
  }
  Reading model;
};
} // namespace ReManga
