#include "ShaderBake.hpp"
#include "Core/SceneDelegate.h"
#include "Screens/Catalog/CatalogViewController.h"
#include "Screens/MangaDetails/Thin/MangaDetailsViewController_Thin.h"
#include "Screens/MangaReader/Cells/MangaReaderPageCell/MangaReaderPageCell.h"
#include "Screens/MangaReader/MangaReaderViewController.h"

#include <DispatchQueue.h>
#include <UIApplication.h>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <romfs/romfs.hpp>

namespace ReManga {
using namespace NXKit;
namespace {
constexpr auto coverURL = "https://shader-bake.invalid/cover";
constexpr auto pageURL = "https://shader-bake.invalid/page";

Json titles() {
  auto result = Json::array();
  for (int index = 1; index <= 30; ++index)
    result.push_back({{"id", index},
                      {"dir", "shader-bake-" + std::to_string(index)},
                      {"main_name", "Иллюстрированный том " + std::to_string(index)},
                      {"secondary_name", "Illustrated volume"},
                      {"cover", {{"mid", coverURL}}},
                      {"description", "Описание иллюстрированного тома для проверки отрисовки."},
                      {"type", {{"name", "Манга"}}},
                      {"issue_year", 2026},
                      {"genres", {{{"id", 1}, {"name", "Приключения"}}}},
                      {"branches", {{{"id", 1}, {"count_chapters", 12},
                                     {"publishers", {{{"name", "Переводчик"}}}}}}}});
  return result;
}

HTTPResponse jsonResponse(const Json &value) {
  const auto text = value.dump();
  HTTPResponse result{200, std::vector<std::byte>(text.size())};
  std::memcpy(result.bytes.data(), text.data(), text.size());
  return result;
}

void scrollDown(const std::shared_ptr<UIScrollView> &scroll, float fraction) {
  const auto insets = scroll->adjustedContentInset();
  const auto range = std::max(0.f, scroll->contentSize().height -
      scroll->bounds().height() + insets.top + insets.bottom);
  scroll->setContentOffset({-insets.left, range * fraction - insets.top}, true);
  scroll->flashScrollIndicators();
}

class ShaderBakeReplay : public std::enable_shared_from_this<ShaderBakeReplay> {
public:
  ShaderBakeReplay(std::shared_ptr<Services> services,
                   const std::shared_ptr<UITabBarController> &tabs)
      : services(std::move(services)), tabs(tabs),
        nav(std::dynamic_pointer_cast<UINavigationController>(tabs->selectedViewController())),
        catalog(std::dynamic_pointer_cast<CatalogViewController>(nav->topViewController())) {}

  void start() {
    steps = {
      {"catalog", [] {}, [this] { return !catalog->viewModel->items.value().empty(); }},
      {"catalog-scroll", [this] { scrollDown(catalog->collectionView, .55f); }},
      {"search-focus", [this] { catalog->searchController->setActive(true); }},
      {"search-results", [this] { catalog->viewModel->searchQuery.accept("том"); },
                         [this] { return !catalog->viewModel->searchItems.value().empty(); }},
      {"search-dismiss", [this] {
         catalog->viewModel->searchQuery.accept({});
         catalog->searchController->setActive(false);
         scrollDown(catalog->collectionView, 0);
       }},
      {"filters", [this] { catalog->viewModel->showFilters(); }},
      {"filters-dismiss", [this] { catalog->dismiss(true); }},
      {"details", [this] {
         detail = SceneDelegate::resolveDetails(services, catalog->viewModel->items.value().front()->model);
         nav->pushViewController(detail, true);
       }, [this] { return detail->viewModel->state.value().kind == ViewModelState::Kind::normal; }},
      {"recommendations", [this] { scrollDown(detail->collectionView, 1); }},
      {"chapters", [this] {
         detail->viewModel->selectorVM->selected.accept(1);
         scrollDown(detail->collectionView, 0);
       }},
      {"comments", [this] { detail->viewModel->selectorVM->selected.accept(2); },
                   [this] { return !detail->viewModel->comments.empty(); }},
      {"reader", [this] {
         std::vector<Chapter> chapters;
         for (const auto &chapter : detail->viewModel->chapters)
           chapters.push_back(chapter->model);
         reader = new_shared<MangaReaderViewController>(
             std::make_shared<MangaReaderViewModel>(services, detail->viewModel->manga, chapters, 0));
         detail->present(reader, true);
       }, [this] {
         for (const auto &path : reader->collectionView->indexPathsForVisibleItems())
           if (auto page = std::dynamic_pointer_cast<MangaReaderPageCell>(
                   reader->collectionView->cellForItemAtIndexPath(path)); page && page->hasDecodedImage())
             return true;
         return false;
       }},
      {"reader-scroll", [this] { scrollDown(reader->collectionView, .55f); }},
      {"reader-dismiss", [this] { reader->dismiss(true); }},
      {"details-pop", [this] { nav->popViewController(true); }},
      {"history", [this] { tabs->setSelectedIndex(1); }},
      {"downloads", [this] { tabs->setSelectedIndex(2); }},
      {"profile", [this] { tabs->setSelectedIndex(3); }},
    };
    advance();
  }

private:
  using Clock = std::chrono::steady_clock;
  struct Step {
    const char *name;
    std::function<void()> enter;
    std::function<bool()> ready = {};
  };
  std::shared_ptr<Services> services;
  std::shared_ptr<UITabBarController> tabs;
  std::shared_ptr<UINavigationController> nav;
  std::shared_ptr<CatalogViewController> catalog;
  std::shared_ptr<MangaDetailsViewController> detail;
  std::shared_ptr<MangaReaderViewController> reader;
  std::vector<Step> steps;
  size_t index = 0;
  Clock::time_point deadline;

  void advance() {
    if (index == steps.size()) {
      std::fputs("NXKIT_SHADER_BAKE_COMPLETE\n", stderr);
      UIApplication::shared->handleSDLQuit();
      return;
    }
    std::fprintf(stderr, "REMANGA_SHADER_BAKE_STAGE %s\n", steps[index].name);
    steps[index].enter();
    deadline = Clock::now() + std::chrono::seconds(20);
    poll();
  }

  void poll() {
    const auto &step = steps[index];
    if (!step.ready || step.ready()) {
      // Give the real render loop time to present the settled stage and any animation.
      DispatchQueue::main()->asyncAfter(.8, [self = shared_from_this()] {
        ++self->index;
        self->advance();
      });
    } else if (Clock::now() < deadline) {
      DispatchQueue::main()->asyncAfter(.1, [self = shared_from_this()] { self->poll(); });
    } else {
      std::fprintf(stderr, "REMANGA_SHADER_BAKE_FAILED %s\n", step.name);
      UIApplication::shared->handleSDLQuit();
    }
  }
};
} // namespace

HTTPResponse shaderBakeFixture(const std::string &url) {
  if (url == coverURL || url == pageURL) {
    const auto &art = romfs::get(url == coverURL ? "switch-icon.jpg" : "icons/ColorWheel.png");
    return {200, {art.data(), art.data() + art.size()}};
  }
  static const auto catalog = titles();
  if (url.find("/search/") != std::string::npos)
    return jsonResponse({{"results", catalog}});
  if (url.find("/similar/") != std::string::npos) {
    auto entries = Json::array();
    for (size_t index = 1; index <= 10; ++index)
      entries.push_back({{"title", catalog[index]}});
    return jsonResponse({{"results", entries}});
  }
  if (url.find("/titles/chapters/?") != std::string::npos) {
    auto chapters = Json::array();
    for (int index = 12; index > 0; --index)
      chapters.push_back({{"id", index}, {"chapter", index}, {"tome", 1},
                          {"name", "Иллюстрации"}, {"score", index}});
    return jsonResponse({{"results", chapters}});
  }
  if (url.find("/titles/chapters/") != std::string::npos) {
    const Json page = {{"link", pageURL}, {"width", 800}, {"height", 1200}};
    return jsonResponse({{"pages", Json::array({Json::array({page, page, page, page})})}});
  }
  if (url.find("/activity/comments/") != std::string::npos)
    return jsonResponse(Json::array({{{"id", 1}, {"text", "Комментарий к иллюстрации"},
                                     {"user", {{"username", "Читатель"}}}}}));
  if (url.find("/forms/titles/") != std::string::npos)
    return jsonResponse({{"content", {{"genres", {{{"id", 1}, {"name", "Приключения"}}}}}}});
  if (url.find("/titles/shader-bake-") != std::string::npos)
    return jsonResponse(catalog.front());
  return {404, {}};
}

void startShaderBake(const std::shared_ptr<Services> &services,
                     const std::shared_ptr<UITabBarController> &tabs) {
  std::make_shared<ShaderBakeReplay>(services, tabs)->start();
}
} // namespace ReManga
