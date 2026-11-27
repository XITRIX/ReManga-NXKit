#pragma once
#include "Screens/Catalog/CatalogViewModel.h"
#include "Screens/Downloads/DownloadsViewModel.h"
#include "Screens/History/HistoryViewModel.h"
#include "Screens/Profile/ProfileViewModel.h"
namespace ReManga {
class MainTabBarViewModel : public MvvmViewModel {
public:
  explicit MainTabBarViewModel(std::shared_ptr<Services> s)
      : catalog(std::make_shared<CatalogViewModel>(s)),
        history(std::make_shared<HistoryViewModel>(s)),
        downloads(std::make_shared<DownloadsViewModel>(s)),
        profile(std::make_shared<ProfileViewModel>(s)) {}
  std::shared_ptr<CatalogViewModel> catalog;
  std::shared_ptr<HistoryViewModel> history;
  std::shared_ptr<DownloadsViewModel> downloads;
  std::shared_ptr<ProfileViewModel> profile;
  const std::vector<std::string> images = {"rectangle.grid.3x2", "clock",
                                           "square.and.arrow.down", "person"};
};
} // namespace ReManga
