#include "ShaderBakeRequest.hpp"
#include "ReMangaShaderABI.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace ReManga {
std::filesystem::path consumeShaderBakeRequest() {
  ::unsetenv("NXKIT_SWITCH_SHADER_BAKE_ID");
  ::unsetenv("NXKIT_SWITCH_BUNDLED_CACHE_ONLY");
  constexpr auto request = "sdmc:/switch/ReManga.shader-bake";
  std::ifstream file(request, std::ios::binary);
  if (!file)
    return {};

  char input[128];
  file.read(input, sizeof(input));
  if (!file.eof()) {
    std::fputs("ReManga: ignoring a shader bake request with an invalid size\n", stderr);
    return {};
  }
  std::istringstream fields(std::string(input, size_t(file.gcount())));
  file.close();
  std::string mode, abi, id, extra;
  if (!(fields >> mode >> abi >> id) || fields >> extra ||
      mode != "verify" || abi != REMANGA_SWITCH_SHADER_ABI ||
      id.size() != 32 || !std::ranges::all_of(id, [](char c) {
        return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
      })) {
    std::fputs("ReManga: ignoring a shader bake request for a different build or mode\n", stderr);
    return {};
  }

  const auto directory = std::filesystem::path("sdmc:/switch/NXKit/shader-bake") / abi / id;
  if (!std::filesystem::create_directories(directory)) {
    std::fputs("ReManga: ignoring an already-used shader bake request\n", stderr);
    return {};
  }
  if (!std::freopen((directory / "run.log").c_str(), "w", stderr))
    throw std::runtime_error("Could not open the shader bake log");
  std::setvbuf(stderr, nullptr, _IONBF, 0);
  if (std::remove(request) != 0)
    throw std::runtime_error("Could not consume the shader bake request");
  if (::setenv("NXKIT_SWITCH_SHADER_BAKE_ID", id.c_str(), 1) != 0 ||
      ::setenv("NXKIT_SWITCH_BUNDLED_CACHE_ONLY", "1", 1) != 0)
    throw std::runtime_error("Could not configure shader coverage verification");
  std::fprintf(stderr, "NXKIT_SHADER_COVERAGE %s %s %s\n",
               mode.c_str(), abi.c_str(), id.c_str());
  return directory;
}
} // namespace ReManga
