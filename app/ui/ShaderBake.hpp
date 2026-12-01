#pragma once

#include "services/Services.hpp"

namespace ReManga {
HTTPResponse shaderBakeFixture(const std::string &url);
void startShaderBake(const std::shared_ptr<Services> &,
                     const std::shared_ptr<NXKit::UITabBarController> &);
}
