#pragma once
#include "services/Services.hpp"
namespace ReManga {
using namespace NXKit;
std::shared_ptr<UITabBarController>
makeRoot(const std::shared_ptr<Services> &services);
// Deterministic in-process traversal, enabled only by --smoke. Logs assertions
// and exits nonzero on failure; ordinary launches never run it.
void startCapture(const std::shared_ptr<Services> &,
                  const std::shared_ptr<UITabBarController> &,
                  const std::string &);
void startSmoke(const std::shared_ptr<Services> &,
                const std::shared_ptr<UITabBarController> &);
} // namespace ReManga
