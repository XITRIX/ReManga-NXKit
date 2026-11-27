#pragma once
#include <string>
namespace ReManga {
struct ApiMangaIdModel {
  std::string id, name;
  bool operator==(const ApiMangaIdModel &) const = default;
};
} // namespace ReManga
