#pragma once
#include "Screens/MangaDetails/Thin/MangaDetailsViewController_Thin.h"
#include "services/Services.hpp"
namespace ReManga {
class SceneDelegate {
public:
  explicit SceneDelegate(std::shared_ptr<Services> s)
      : services(std::move(s)) {}
  std::shared_ptr<NXKit::UITabBarController> resolveRootVC();
  // Typed C++ translation of the source Router's Details resolution.
  static std::shared_ptr<MangaDetailsViewController>
  resolveDetails(const std::shared_ptr<Services> &, Manga);

private:
  std::shared_ptr<Services> services;
};
} // namespace ReManga
