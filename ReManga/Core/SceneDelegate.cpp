#include "Screens/Catalog/CatalogViewController.h"
#include "Screens/CatalogFilters/CatalogFiltersViewController.h"
#include "Screens/DownloadDetails/DownloadDetailsViewController.h"
#include "Screens/Downloads/DownloadsViewController.h"
#include "Screens/History/HistoryViewController.h"
#include "Screens/MangaDetails/Thin/MangaDetailsViewController_Thin.h"
#include "Screens/MangaReader/Cells/MangaReaderPageCell/MangaReaderPageCell.h"
#include "Screens/MangaReader/MangaReaderViewController.h"
#include "Screens/Profile/ProfileViewController.h"
#include "Utils/Extensions/String+Extensions.h"
#include "Utils/Properties.h"
#include <DispatchQueue.h>
#include <UIApplication.h>
#include <UIKit.h>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <numeric>
#include <set>

#include "SceneDelegate.h"
#include "Screens/MainTabBarViewModel.h"
#include "Screens/MangaReaderComments/MangaReaderCommentsViewController.h"
namespace ReManga {
using namespace NXKit;
namespace {
void openDetails(const std::shared_ptr<UIViewController> &,
                 const std::shared_ptr<Services> &, Manga);
void openReader(const std::shared_ptr<UIViewController> &from,
                const std::shared_ptr<Services> &services, Manga manga,
                std::vector<Chapter> chapters, size_t index,
                bool offline = false, size_t page = 0) {
  if (chapters.empty() || index >= chapters.size())
    return;
  auto model = std::make_shared<MangaReaderViewModel>(
      services, std::move(manga), std::move(chapters), index, offline, page);
  auto reader = new_shared<MangaReaderViewController>(model);
  model->showComments = [weak =
                             std::weak_ptr<MangaReaderViewController>(reader),
                         source = model->commentsVM] {
    if (auto reader = weak.lock()) {
      if (reader->viewModel->chapterUnavailable)
        return;
      auto vm = std::make_shared<MangaReaderCommentsViewModel>(source);
      reader->present(new_shared<UINavigationController>(
                          new_shared<MangaReaderCommentsViewController>(vm)),
                      true);
    }
  };
  from->present(reader, true);
}
std::shared_ptr<MangaDetailsViewController>
makeDetailsController(const std::shared_ptr<Services> &services, Manga manga) {
  auto model =
      std::make_shared<MangaDetailsViewModel>(std::move(manga), services);
  auto controller = new_shared<MangaDetailsViewController>(model);
  auto weak = std::weak_ptr<MangaDetailsViewController>(controller);
  model->navigateToReader =
      [weak, services](const Manga &manga, std::vector<Chapter> chapters,
                       size_t index, bool offline, size_t page) {
        if (auto from = weak.lock())
          openReader(from, services, manga, std::move(chapters), index, offline,
                     page);
      };
  model->navigateToDetails = [weak, services](Manga manga) {
    if (auto from = weak.lock())
      openDetails(from, services, std::move(manga));
  };
  model->tagSelected = [weak, services](Tag tag) {
    if (auto from = weak.lock()) {
      CatalogViewConfig config;
      config.title = capitalizedSentence(tag.name);
      config.filters = {tag};
      config.isSearchAvailable = false;
      config.isFiltersAvailable = false;
      config.isApiSwitchAvailable = false;
      auto model = std::make_shared<CatalogViewModel>(services, config);
      auto catalog = new_shared<CatalogViewController>(model, services);
      model->navigateToDetails =
          [weak = std::weak_ptr<CatalogViewController>(catalog),
           services](const Manga &m) {
            if (auto from = weak.lock())
              openDetails(from, services, m);
          };
      from->show(catalog);
    }
  };
  return controller;
}
void openDetails(const std::shared_ptr<UIViewController> &from,
                 const std::shared_ptr<Services> &services, Manga manga) {
  from->show(makeDetailsController(services, std::move(manga)));
}
} // namespace
std::shared_ptr<UITabBarController> SceneDelegate::resolveRootVC() {
  const auto services = this->services;
  MainTabBarViewModel model(services);
  auto tabs = new_shared<UITabBarController>();
  auto catalogModel = model.catalog;
  auto catalog = new_shared<CatalogViewController>(catalogModel, services);
  catalogModel->navigateToDetails =
      [weak = std::weak_ptr<CatalogViewController>(catalog),
       services](const Manga &manga) {
        if (auto from = weak.lock())
          openDetails(from, services, manga);
      };
  catalogModel->navigateToFilters =
      [weak = std::weak_ptr<CatalogViewController>(catalog), services] {
        if (auto from = weak.lock()) {
          auto vm = std::make_shared<CatalogFiltersViewModel>(
              services, from->viewModel->filters);
          from->present(new_shared<UINavigationController>(
                            new_shared<CatalogFiltersViewController>(vm)),
                        true);
        }
      };
  auto historyModel = model.history;
  auto history = new_shared<HistoryViewController>(historyModel);
  historyModel->navigateToDetails =
      [weak = std::weak_ptr<HistoryViewController>(history),
       services](const Manga &manga) {
        if (auto from = weak.lock())
          openDetails(from, services, manga);
      };
  historyModel->continueReading = [weak = std::weak_ptr<HistoryViewController>(
                                       history),
                                   services](const Reading &reading) {
    if (auto from = weak.lock()) {
      auto model =
          std::make_shared<MangaDetailsViewModel>(reading.manga, services);
      from->viewModel->pendingDetails = model;
      model->navigateToReader =
          [weak, services](const Manga &manga, std::vector<Chapter> chapters,
                           size_t index, bool offline, size_t page) {
            if (auto from = weak.lock())
              openReader(from, services, manga, chapters, index, offline, page);
          };
      model->disposeBag.push_back(model->isChaptersFetchingDone.bind(
          [weak,
           modelWeak = std::weak_ptr<MangaDetailsViewModel>(model)](bool done) {
            if (done)
              if (auto from = weak.lock()) {
                if (auto model = modelWeak.lock())
                  model->continueReading();
                from->viewModel->finishContinue();
              }
          }));
      model->disposeBag.push_back(model->state.bind([weak](const auto &state) {
        if (state.kind == ViewModelState::Kind::error)
          if (auto from = weak.lock()) {
            from->viewModel->state.accept(state);
            from->viewModel->finishContinue();
          }
      }));
      model->binding();
    }
  };
  auto downloadsModel = model.downloads;
  auto downloads = new_shared<DownloadsViewController>(downloadsModel);
  downloadsModel->navigateToDetails =
      [weak = std::weak_ptr<DownloadsViewController>(downloads),
       services](const Manga &manga) {
        if (auto from = weak.lock()) {
          auto vm = std::make_shared<DownloadDetailsViewModel>(manga, services);
          auto details = new_shared<DownloadDetailsViewController>(vm);
          vm->navigateToReader =
              [weak = std::weak_ptr<DownloadDetailsViewController>(details),
               services](const Manga &m, std::vector<Chapter> c, size_t i) {
                if (auto from = weak.lock())
                  openReader(from, services, m, c, i, true);
              };
          from->show(details);
        }
      };
  auto profileModel = model.profile;
  auto profile = new_shared<ProfileViewController>(profileModel);
  profileModel->showAuthScreen = [weak = std::weak_ptr<ProfileViewController>(
                                      profile)](const std::string &key) {
    if (auto from = weak.lock())
      from->viewModel->state.accept(
          {ViewModelState::Kind::error, "Авторизация " +
                                            Properties::backendTitle(key) +
                                            " ещё не перенесена"});
  };
  std::vector<std::shared_ptr<UIViewController>> roots = {catalog, history,
                                                          downloads, profile};
  const auto &icons = model.images;
  std::vector<std::shared_ptr<UIViewController>> controllers;
  for (size_t i = 0; i < roots.size(); ++i) {
    auto nav = new_shared<UINavigationController>(roots[i]);
    nav->navigationBar()->setPrefersLargeTitles(true);
    nav->setTabBarItem(std::make_shared<UITabBarItem>(
        roots[i]->title(), UIImage::systemImageNamed(icons[i]),
        UIImage::systemImageNamed(icons[i] + ".fill")));
    controllers.push_back(nav);
  }
  tabs->setViewControllers(controllers);
  return tabs;
}
std::shared_ptr<MangaDetailsViewController>
SceneDelegate::resolveDetails(const std::shared_ptr<Services> &services,
                              Manga manga) {
  return makeDetailsController(services, std::move(manga));
}
} // namespace ReManga
