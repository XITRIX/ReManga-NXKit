#pragma once
#include <string>
namespace ReManga {
struct ApiMangaBookmarkModel {
  std::string id, name;
  bool operator==(const ApiMangaBookmarkModel &) const = default;
};
} // namespace ReManga
