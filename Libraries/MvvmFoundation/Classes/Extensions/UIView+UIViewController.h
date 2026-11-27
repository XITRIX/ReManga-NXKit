#pragma once
#include <UIView.h>
#include <UIViewController.h>
namespace ReManga {
inline std::shared_ptr<NXKit::UIViewController>
viewController(std::shared_ptr<NXKit::UIView> view) {
  for (auto responder = view->next(); responder; responder = responder->next())
    if (auto controller =
            std::dynamic_pointer_cast<NXKit::UIViewController>(responder))
      return controller;
  return {};
}
} // namespace ReManga
