#pragma once
#include "services/Services.hpp"
#include <UIApplicationDelegate.h>
namespace ReManga {
class App : public NXKit::UIApplicationDelegate {
public:
  bool smoke = false;
  std::string capture;
#ifdef PLATFORM_SWITCH2
  std::filesystem::path shaderBakeDirectory;
#endif
  bool applicationDidFinishLaunchingWithOptions(
      NXKit::UIApplication *, std::map<std::string, std::any>) override;
  void applicationDidEnterBackground(NXKit::UIApplication *) override {
    if (services)
      services->flush();
  }
  void applicationWillTerminate(NXKit::UIApplication *) override {
    if (services)
      services->flush();
  }

private:
  std::shared_ptr<Services> services;
};
} // namespace ReManga
