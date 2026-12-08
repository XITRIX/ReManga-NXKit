#pragma once
#include <optional>
#include <string>
namespace ReManga {
struct ApiMangaUserModel {
  std::string id, username;
  std::optional<std::string> image, currency;
  bool operator==(const ApiMangaUserModel &) const = default;
};
} // namespace ReManga
