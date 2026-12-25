#pragma once
#include "Utils/Binding/BehaviorRelay.h"
#include "services/Services.hpp"
#include <UIApplication.h>
namespace ReManga {
class Properties {
public:
  static Properties &shared() {
    static Properties instance;
    return instance;
  }
  BehaviorRelay<std::string> backendKey{std::string("remanga")};
  BehaviorRelay<NXKit::UIColor> tintColor{NXKit::UIColor::systemBlue};
  void configure(const std::shared_ptr<Services> &services) {
    this->services = services;
    tintColor.accept(services->tintColor());
    backendKey.accept(services->backendKey());
  }
  void setTintColor(NXKit::UIColor color, bool persist = true) {
    tintColor.accept(color);
    if (auto s = services.lock(); s && persist)
      s->setTintColor(color);
    if (auto window = NXKit::UIApplication::shared->keyWindow.lock())
      window->setTintColor(color);
  }
  void selectBackend(std::string key) {
    backendKey.accept(key);
    if (auto s = services.lock())
      s->setBackendKey(std::move(key));
  }
  static std::string backendTitle(const std::string &key) {
    return key == "newmanga"   ? "NewManga"
           : key == "mangadex" ? "MangaDex"
                               : "Re:Manga";
  }

private:
  Properties() = default;
  std::weak_ptr<Services> services;
};
} // namespace ReManga
