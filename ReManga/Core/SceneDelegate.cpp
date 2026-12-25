#include "Api/ReManga/ReMangaApi.h"
#include "Screens/Bookmarks/BookmarksViewController.h"
#include "Screens/Catalog/CatalogViewController.h"
#include "Screens/CatalogFilters/CatalogFiltersViewController.h"
#include "Screens/DownloadDetails/DownloadDetailsViewController.h"
#include "Screens/Downloads/DownloadsViewController.h"
#include "Screens/History/HistoryViewController.h"
#include "Screens/MangaDetails/Thin/MangaDetailsViewController_Thin.h"
#include "Screens/MangaReader/Cells/MangaReaderPageCell/MangaReaderPageCell.h"
#include "Screens/MangaReader/MangaReaderViewController.h"
#include "Screens/Profile/ProfileViewController.h"
#include "Screens/ProfileDetails/ProfileDetailsViewController.h"
#include "Utils/Extensions/String+Extensions.h"
#include "Utils/Properties.h"
#include <DispatchQueue.h>
#include <UIApplication.h>
#include <UIKit.h>
#include <UIPress.h>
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
                bool offline, size_t page = 0,
                std::shared_ptr<MangaDetailsViewModel> titleVM = {}) {
  if (chapters.empty() || index >= chapters.size())
    return;
  auto model = std::make_shared<MangaReaderViewModel>(
      services, std::move(manga), std::move(chapters), index, offline, page);
  model->titleVM = std::move(titleVM);
  if (model->titleVM) {
    model->chapterPurchased = [weak = std::weak_ptr(model->titleVM)](const std::string &id) {
      if (auto vm = weak.lock())
        for (auto &chapter : vm->chapters)
          if (chapter->model.id == id) {
            chapter->model.isAvailable = true;
            chapter->isAvailable.accept(true);
            chapter->unlocked.accept(true);
          }
    };
  }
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
                     page, from->viewModel);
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
          [weak, services, title = std::weak_ptr(model)](const Manga &manga, std::vector<Chapter> chapters,
                           size_t index, bool offline, size_t page) {
            if (auto from = weak.lock())
              openReader(from, services, manga, std::move(chapters), index, offline, page, title.lock());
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
  profileModel->showAuthScreen = [weak = std::weak_ptr<ProfileViewController>(profile),
                                  services](const std::string &key) {
    if (auto from = weak.lock()) {
      if (key == "remanga") {
        ReMangaApi(services).showAuthScreen(from);
      } else {
        from->viewModel->state.accept(
            {ViewModelState::Kind::error, "Авторизация " +
                Properties::backendTitle(key) + " ещё не перенесена"});
      }
    }
  };
  profileModel->showProfileDetails = [weak = std::weak_ptr<ProfileViewController>(profile), services] {
    if (auto from = weak.lock()) {
      auto model = std::make_shared<ProfileDetailsViewModel>(services);
      auto controller = new_shared<ProfileDetailsViewController>(model);
      auto details = std::weak_ptr<ProfileDetailsViewController>(controller);
      model->showBookmarks = [details, services] {
        if (auto owner = details.lock()) {
          auto bookmarks = std::make_shared<BookmarksViewModel>(services);
          auto screen = new_shared<BookmarksViewController>(bookmarks, services);
          bookmarks->navigateToDetails = [weakScreen = std::weak_ptr<BookmarksViewController>(screen),
                                          services](const Manga &manga) {
            if (auto from = weakScreen.lock())
              openDetails(from, services, manga);
          };
          owner->show(screen);
        }
      };
      model->dismissProfile = [details] {
        if (auto owner = details.lock())
          if (auto navigation = owner->navigationController())
            navigation->popViewController(true);
      };
      from->show(controller);
    }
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
  const auto weakTabs = std::weak_ptr<UITabBarController>(tabs);
  tabs->registerAction(UIResponderAction{
      .identifier = "ReManga.focusTabBar",
      .inputIdentifier = UIResponderActionInputMenu,
      .action = UIAction("Вкладки", [weakTabs] {
        if (const auto controller = weakTabs.lock())
          if (const auto window = controller->view()->window())
            window->focusSystem()->requestFocusUpdate(controller->tabBar());
      }),
      .matches = [](const auto &press) {
        return press && press->gamepadKey() && press->type() == UIPressType::menu;
      },
      .canPerform = [weakTabs] {
        const auto controller = weakTabs.lock();
        const auto navigation = controller ? std::dynamic_pointer_cast<UINavigationController>(
            controller->selectedViewController()) : nullptr;
        return navigation && navigation->viewControllers().size() == 1;
      },
  });
  return tabs;
}
std::shared_ptr<MangaDetailsViewController>
SceneDelegate::resolveDetails(const std::shared_ptr<Services> &services,
                              Manga manga) {
  return makeDetailsController(services, std::move(manga));
}
} // namespace ReManga
