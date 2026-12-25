#include "Screens.hpp"
#include "Screens/Catalog/CatalogViewController.h"
#include "Screens/CatalogFilters/CatalogFiltersViewController.h"
#include "Screens/DownloadDetails/DownloadDetailsViewController.h"
#include "Screens/Downloads/DownloadsViewController.h"
#include "Screens/History/HistoryViewController.h"
#include "Screens/MangaDetails/Thin/MangaDetailsViewController_Thin.h"
#include "Screens/MangaDetails/Cells/MangaDetailsMakeCommentCell/MangaDetailsMakeCommentCell.h"
#include "Screens/MangaReader/Cells/MangaReaderPageCell/MangaReaderPageCell.h"
#include "Screens/MangaReader/MangaReaderViewController.h"
#include "Screens/MangaReader/OfflineMangaReaderViewModel.h"
#include "Screens/Profile/ProfileViewController.h"
#include "Screens/Profile/Cells/ProfileColorPickerCell/ProfileColorPickerCell.h"
#include "Utils/Properties.h"
#include <DispatchQueue.h>
#include <SDL3/SDL.h>
#include <UIApplication.h>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <numeric>
#include <set>
#include <typeinfo>

#include "Core/SceneDelegate.h"
namespace ReManga {
using namespace NXKit;
std::shared_ptr<UITabBarController>
makeRoot(const std::shared_ptr<Services> &services) {
  return SceneDelegate(services).resolveRootVC();
}
namespace {
struct SmokeWait : std::enable_shared_from_this<SmokeWait> {
  std::function<bool()> ready;
  std::function<void()> complete;
  std::string stage;
  std::chrono::steady_clock::time_point deadline =
      std::chrono::steady_clock::now() + std::chrono::seconds(90);
  void tick() {
    if (ready()) {
      SDL_Log("REMANGA_WAIT ready: %s", stage.c_str());
      complete();
      return;
    }
    if (std::chrono::steady_clock::now() > deadline) {
      SDL_Log("REMANGA_SMOKE FAIL timeout: %s", stage.c_str());
      std::exit(10);
    }
    DispatchQueue::main()->asyncAfter(
        0.25, [self = shared_from_this()] { self->tick(); });
  }
};
void waitFor(std::string stage, std::function<bool()> ready,
             std::function<void()> complete) {
  auto wait = std::make_shared<SmokeWait>();
  SDL_Log("REMANGA_WAIT begin: %s", stage.c_str());
  wait->stage = std::move(stage);
  wait->ready = std::move(ready);
  wait->complete = std::move(complete);
  wait->tick();
}
bool decodedVisiblePage(
    const std::shared_ptr<MangaReaderViewController> &reader) {
  for (auto path : reader->collectionView->indexPathsForVisibleItems())
    if (auto cell = std::dynamic_pointer_cast<MangaReaderPageCell>(
            reader->collectionView->cellForItemAtIndexPath(path));
        cell && cell->hasDecodedImage())
      return true;
  return false;
}
// Capture-only input goes through SDL and UIApplication's normal touch path.
// Coordinates are derived from the actual view hierarchy, never a device size.
void captureTap(const std::shared_ptr<UIView> &view, NXPoint local) {
  auto window=view->window();
  if(!window)return;
  const auto point=view->convertToView(local,window);
  const auto size=SkiaCtx::main()->getSize();
  SDL_Event event{};event.type=SDL_EVENT_FINGER_DOWN;
  event.tfinger.timestamp=SDL_GetTicksNS();event.tfinger.touchID=734;
  event.tfinger.fingerID=734;event.tfinger.x=point.x/size.width;
  event.tfinger.y=point.y/size.height;
  SDL_PushEvent(&event);
  DispatchQueue::main()->asyncAfter(.1,[event]()mutable{
    event.type=SDL_EVENT_FINGER_UP;event.tfinger.timestamp=SDL_GetTicksNS();
    SDL_PushEvent(&event);
  });
}
template<class T>std::shared_ptr<T> descendant(const std::shared_ptr<UIView>& root) {
  if(auto found=std::dynamic_pointer_cast<T>(root))return found;
  for(auto child:root->subviews())if(auto found=descendant<T>(child))return found;
  return nullptr;
}
void dumpCaptureTree(const std::shared_ptr<UIView> &view, int depth = 0) {
  if (!view || depth > 24 || view->isHidden()) return;
  const auto f = view->frame();
  SDL_Log("REMANGA_TREE %*s%s frame=(%.3f,%.3f,%.3f,%.3f) safe=(%.3f,%.3f,%.3f,%.3f)",
          depth * 2, "", typeid(*view).name(), f.minX(), f.minY(), f.width(), f.height(),
          view->safeAreaInsets().top, view->safeAreaInsets().left,
          view->safeAreaInsets().bottom, view->safeAreaInsets().right);
  if (auto label = std::dynamic_pointer_cast<UILabel>(view))
    SDL_Log("REMANGA_TEXT %*s%s", depth * 2, "", label->text().c_str());
  if (auto scroll = std::dynamic_pointer_cast<UIScrollView>(view)) {
    const auto i = scroll->adjustedContentInset();
    SDL_Log("REMANGA_SCROLL offset=(%.3f,%.3f) content=(%.3f,%.3f) adjusted=(%.3f,%.3f,%.3f,%.3f)",
            scroll->contentOffset().x, scroll->contentOffset().y,
            scroll->contentSize().width, scroll->contentSize().height,
            i.top, i.left, i.bottom, i.right);
  }
  for (auto child : view->subviews()) dumpCaptureTree(child, depth + 1);
}
} // namespace
void startCapture(const std::shared_ptr<Services> &services,
                  const std::shared_ptr<UITabBarController> &tabs,
                  const std::string &target) {
#ifdef REMANGA_SWIPE_COMPARISON
  if (target == "history-swipe") {
    // App::applicationDidFinishLaunchingWithOptions isolates each capture.
    for (auto [id, title] :
         {std::pair{"3", "Оставить"},
          {"2", "Удаление длинной строки с названием в несколько строк для "
                "проверки высоты ячейки истории"},
          {"1", "Удаление короткой строки"}})
      services->remember(Manga{id, id, title}, Chapter{id, id}, 0);
    tabs->setSelectedIndex(1);
    return;
  }
#endif
  if (target == "comment-input") {
    DispatchQueue::main()->asyncAfter(.5, [tabs] {
      auto cell = new_shared<MangaDetailsMakeCommentCell>();
      auto model = std::make_shared<MangaDetailsMakeCommentViewModel>();
      cell->setup(model);
      auto host = tabs->view();
      host->addSubview(cell);
      auto editor = descendant<UITextView>(cell);
      auto send = descendant<UIButton>(cell);
      auto box = editor->superview().lock();
      for (auto draft : {"", "One line", "One\nTwo\nThree", ""}) {
        model->commentText.accept(draft);
        const auto size = cell->sizeThatFits(host->bounds().size);
        cell->setFrame({0, host->bounds().midY() - size.height, size.width, size.height});
        cell->layoutIfNeeded();
        const auto width = send->frame().minX(), height = box->bounds().height();
        auto hits = [&](NXPoint point, const std::shared_ptr<UIView> &target) {
          auto hit = cell->hitTest(box->convertToView(point, cell), nullptr);
          return hit && (hit == target || hit->isDescendantOf(target));
        };
        for (auto x : {1.f, width / 2, width - 1})
          for (auto y : {1.f, height / 2, height - 1})
            if (!hits({x, y}, editor)) {
              SDL_Log("REMANGA_COMMENT_INPUT FAIL at %.1f,%.1f", x, y);
              std::exit(11);
            }
        if (send->isEnabled() && !hits({send->frame().midX(), send->frame().midY()}, send))
          std::exit(12);
      }
      captureTap(box, {box->bounds().midX(), box->bounds().midY()});
      DispatchQueue::main()->asyncAfter(.75, [editor] {
        SDL_Log("REMANGA_COMMENT_INPUT %s", editor->isFirstResponder() ? "PASS" : "FAIL focus");
      });
    });
    return;
  }
  DispatchQueue::main()->asyncAfter(15, [weak = std::weak_ptr<UITabBarController>(tabs), target] {
    if (auto tabs = weak.lock()) {
      SDL_Log("REMANGA_CAPTURE_STATE %s", target.c_str());
      dumpCaptureTree(UIApplication::shared->keyWindow.lock());
    }
  });
  if (target == "profile" || target == "history" || target == "downloads" || target=="color-picker") {
    DispatchQueue::main()->asyncAfter(1, [tabs,target] {
      tabs->setSelectedIndex(target=="history"?1:target=="downloads"?2:3);
      DispatchQueue::main()->asyncAfter(.5, [tabs,target] {
        if(target=="history"||target=="downloads")return;
        auto nav = std::dynamic_pointer_cast<UINavigationController>(
            tabs->selectedViewController());
        auto profile = std::dynamic_pointer_cast<ProfileViewController>(
            nav->topViewController());
        auto c = profile->collectionView;
        const auto in = c->adjustedContentInset();
        SDL_Log("REMANGA_PROFILE_GEOMETRY prefers=%d mode=%d bar=%f offset=%f "
                "adjusted=%f size=%f viewport=%f",
                nav->navigationBar()->prefersLargeTitles(),
                int(profile->navigationItem()->largeTitleDisplayMode()),
                nav->navigationBar()->frame().height(), c->contentOffset().y,
                in.top, c->contentSize().height, c->bounds().height());
        if(target=="color-picker") {
          if(auto cell=descendant<ProfileColorPickerCell>(profile->view()))
            if(auto scroll=descendant<UIScrollView>(cell))
              if(!scroll->subviews().empty()) {
                auto content=scroll->subviews().front();
                if(!content->subviews().empty()){
                  auto control=content->subviews().front();
                  captureTap(control,{control->bounds().width()/2,control->bounds().height()/2});
                }
              }
        }
      });
    });
    return;
  }
  auto nav = std::dynamic_pointer_cast<UINavigationController>(
      tabs->selectedViewController());
  auto catalog = std::dynamic_pointer_cast<CatalogViewController>(
      nav->topViewController());
  waitFor(
      "capture catalog", [catalog] { return !catalog->viewModel->loading(); },
      [services, nav, catalog, target] {
        if (catalog->viewModel->items.value().empty())
          return;
        if(target=="catalog")return;
        if(target=="catalog-scrolled") {catalog->collectionView->setContentOffset({0,100},false);return;}
        if(target=="search") {catalog->searchController->setActive(true);catalog->searchController->searchBar()->becomeFirstResponder();return;}
        if(target=="filters"||target=="filters-expanded") {
          catalog->viewModel->showFilters();
          if(target=="filters-expanded")DispatchQueue::main()->asyncAfter(1,[nav]{
            auto presented=std::dynamic_pointer_cast<UINavigationController>(nav->presentedViewController());
            if(!presented)presented=std::dynamic_pointer_cast<UINavigationController>(std::dynamic_pointer_cast<UIViewController>(nav->tabBarController())->presentedViewController());
            if(presented)if(auto filters=std::dynamic_pointer_cast<CatalogFiltersViewController>(presented->topViewController()))
              if(auto cell=filters->collectionView->cellForItemAtIndexPath({0,0}))
                captureTap(cell,{cell->bounds().width()-20,cell->bounds().height()/2});
          });
          return;
        }
        auto detail = SceneDelegate::resolveDetails(
            services, catalog->viewModel->items.value()[
                (target == "reader-page" || target == "reader-comments") &&
                        catalog->viewModel->items.value().size() > 1
                    ? 1 : 0]->model);
        nav->pushViewController(detail, true);
        waitFor(
            "capture details",
            [detail] {
              return detail->viewModel->state.value().kind !=
                     ViewModelState::Kind::loading;
            },
            [detail, target] {
              if (target == "chapters")
                detail->viewModel->selectorVM->selected.accept(1);
              if (target == "comments")
                detail->viewModel->selectorVM->selected.accept(2);
              if (target == "reader" || target == "reader-page" || target=="reader-comments") {
                const auto &chapters = detail->viewModel->chapters;
                if (target == "reader") {
                  const auto chapter = std::find_if(
                      chapters.begin(), chapters.end(), [](const auto &vm) {
                        return vm->model.number == "0";
                      });
                  if (chapter != chapters.end())
                    detail->viewModel->itemSelected(*chapter);
                } else {
                  const auto chapter = std::find_if(
                      chapters.rbegin(), chapters.rend(), [](const auto &vm) {
                        return vm->model.isAvailable;
                      });
                  if (chapter != chapters.rend())
                    detail->viewModel->itemSelected(*chapter);
                }
                if(target=="reader-comments")DispatchQueue::main()->asyncAfter(2,[detail]{
                  auto reader=std::dynamic_pointer_cast<MangaReaderViewController>(std::dynamic_pointer_cast<UIViewController>(detail->tabBarController())->presentedViewController());
                  if(reader&&reader->viewModel->showComments)reader->viewModel->showComments();
                });
              }
            });
      });
}
void startSmoke(const std::shared_ptr<Services> &services,
                const std::shared_ptr<UITabBarController> &tabs) {
  auto nav = std::dynamic_pointer_cast<UINavigationController>(
      tabs->selectedViewController());
  auto catalog = std::dynamic_pointer_cast<CatalogViewController>(
      nav->topViewController());
  waitFor(
      "catalog",
      [catalog] {
        return catalog->viewIsLoaded() && !catalog->viewModel->loading();
      },
      [services, tabs, nav, catalog] {
        if (catalog->viewModel->items.value().empty()) {
          SDL_Log("REMANGA_SMOKE FAIL catalog: %s",
                  catalog->viewModel->state.value().error.c_str());
          std::exit(2);
        }
        catalog->collectionView->layoutIfNeeded();
        SDL_Log("REMANGA_SMOKE catalog=%zu materialized=%zu",
                catalog->viewModel->items.value().size(),
                catalog->collectionView->indexPathsForVisibleItems().size());
        if (catalog->collectionView->indexPathsForVisibleItems().size() > 40)
          std::exit(3);
        for (size_t i = 1; i < 4; ++i) {
          tabs->setSelectedIndex(i);
          tabs->view()->layoutIfNeeded();
        }
        tabs->setSelectedIndex(0);
        auto chosen = std::find_if(
            catalog->viewModel->items.value().begin(),
            catalog->viewModel->items.value().end(),
            [](const auto &vm) { return vm->model.slug == "the-pick-me-up_"; });
        auto manga = chosen == catalog->viewModel->items.value().end()
                         ? catalog->viewModel->items.value().front()->model
                         : (*chosen)->model;
        auto detail = SceneDelegate::resolveDetails(services, manga);
        nav->pushViewController(detail, false);
        waitFor(
            "source details/chapters",
            [detail] {
              return detail->viewModel->isChaptersFetchingDone.value() ||
                     detail->viewModel->state.value().kind ==
                         ViewModelState::Kind::error;
            },
            [services, detail] {
              auto vm = detail->viewModel;
              if (vm->chapters.empty() ||
                  vm->state.value().kind == ViewModelState::Kind::error) {
                SDL_Log("REMANGA_SMOKE FAIL chapters: %s",
                        vm->state.value().error.c_str());
                std::exit(4);
              }
              const auto checkRows = [&] {
                const auto collection = detail->collectionView;
                const auto delegate = std::dynamic_pointer_cast<UICollectionViewDelegate>(
                    collection->delegate.lock());
                const auto &sections = vm->items.value();
                for (size_t s = 0; s < sections.size(); ++s) {
                  const auto &rows = sections[s]->items;
                  for (size_t i = 0; i < rows.size(); ++i) {
                    const IndexPath path{int(i), int(s)};
                    const bool chapter = bool(std::dynamic_pointer_cast<MangaDetailsChapterViewModel>(rows[i]));
                    if (!delegate ||
                        delegate->collectionViewShouldHighlightItemAtIndexPath(collection, path) != chapter ||
                        delegate->collectionViewShouldSelectItemAtIndexPath(collection, path) != chapter) {
                      SDL_Log("REMANGA_SMOKE FAIL selection: %s", rows[i]->reusableId().c_str());
                      std::exit(4);
                    }
                  }
                }
              };
              checkRows();
              vm->selectorVM->selected.accept(1);
              detail->collectionView->layoutIfNeeded();
              checkRows();
              SDL_Log("REMANGA_SMOKE source_chapters=%zu sections=%zu",
                      vm->chapters.size(), vm->items.value().size());
              vm->selectorVM->selected.accept(2);
              detail->collectionView->layoutIfNeeded();
              checkRows();
              vm->selectorVM->selected.accept(0);
              detail->collectionView->layoutIfNeeded();
              std::vector<Chapter> chapters;
              for (auto c : vm->chapters)
                chapters.push_back(c->model);
              size_t index = chapters.size() - 1;
              while (index > 0 && !chapters[index].isAvailable)
                --index;
              auto model = std::make_shared<MangaReaderViewModel>(
                  services, vm->manga, chapters, index);
              model->titleVM = vm;
              auto reader = new_shared<MangaReaderViewController>(model);
              detail->present(reader, false);
              waitFor(
                  "source reader pages",
                  [model] {
                    return !model->pages.value().empty() ||
                           model->state.value().kind ==
                               ViewModelState::Kind::error;
                  },
                  [services, reader, model] {
                    if (model->pages.value().empty()) {
                      SDL_Log("REMANGA_SMOKE FAIL pages: %s",
                              model->state.value().error.c_str());
                      std::exit(5);
                    }
                    reader->collectionView->setContentOffset({0, 500}, false);
                    reader->collectionView->layoutIfNeeded();
                    if (!services->reading(model->manga.id)) {
                      SDL_Log("REMANGA_SMOKE FAIL history");
                      std::exit(6);
                    }
                    waitFor(
                        "source page image decode",
                        [reader] { return decodedVisiblePage(reader); },
                        [services, model, reader] {
                          auto chapter =
                              model->chapters[model->currentChapter.value()];
                          const auto count = model->pages.value().size() - 1;
                          const bool existed =
                              services->isDownloaded(chapter.id);
                          services->download(
                              model->manga, chapter, [](size_t, size_t) {},
                              [services, chapter, count, existed, reader,
                               model](auto result) {
                                if (!result) {
                                  SDL_Log("REMANGA_SMOKE FAIL download: %s",
                                          result.error.c_str());
                                  std::exit(8);
                                }
                                services->pages(
                                    chapter.id, true,
                                    [services, chapter, count, existed, reader,
                                     model](auto offline) {
                                      if (!offline ||
                                          offline.value.size() != count) {
                                        SDL_Log("REMANGA_SMOKE FAIL offline "
                                                "manifest");
                                        std::exit(9);
                                      }
                                      auto offlineModel = std::make_shared<
                                          OfflineMangaReaderViewModel>(
                                          services, model->manga,
                                          std::vector{chapter}, 0);
                                      auto offlineReader =
                                          new_shared<MangaReaderViewController>(
                                              offlineModel);
                                      reader->present(offlineReader, false);
                                      waitFor(
                                          "offline source reader",
                                          [offlineModel] {
                                            return !offlineModel->pages.value()
                                                        .empty() ||
                                                   offlineModel->state.value()
                                                           .kind ==
                                                       ViewModelState::Kind::
                                                           error;
                                          },
                                          [services, chapter, count, existed,
                                           offlineReader, offlineModel] {
                                            if (offlineModel->pages.value()
                                                    .empty()) {
                                              SDL_Log("REMANGA_SMOKE FAIL "
                                                      "offline reader");
                                              std::exit(11);
                                            }
                                            offlineReader->collectionView
                                                ->layoutIfNeeded();
                                            auto attributes =
                                                offlineReader->collectionView
                                                    ->collectionViewLayout()
                                                    ->layoutAttributesForItemAtIndexPath(
                                                        {int(count / 2), 0});
                                            if (attributes)
                                              offlineReader->collectionView
                                                  ->setContentOffset(
                                                      {0, attributes->frame
                                                              .minY()},
                                                      false);
                                            offlineReader->collectionView
                                                ->layoutIfNeeded();
                                            waitFor(
                                                "offline source image decode",
                                                [offlineReader] {
                                                  return decodedVisiblePage(
                                                      offlineReader);
                                                },
                                                [services, chapter, count,
                                                 existed] {
                                                  if (!existed)
                                                    services->removeDownload(
                                                        chapter.id);
                                                  SDL_Log(
                                                      "REMANGA_SMOKE PASS "
                                                      "source_pages=%zu "
                                                      "decoded=1 download=1 "
                                                      "offline=1 offline_ui=1",
                                                      count);
                                                  std::exit(0);
                                                });
                                          });
                                    });
                              });
                        });
                  });
            });
      });
}
} // namespace ReManga
