#pragma once

#include <filesystem>

namespace ReManga {
// Call before UIApplicationMain creates the Vulkan context.
std::filesystem::path consumeShaderBakeRequest();
}
