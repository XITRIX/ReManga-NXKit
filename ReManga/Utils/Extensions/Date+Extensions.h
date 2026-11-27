#pragma once
#include <string>
namespace ReManga {
inline std::string displayDate(const std::string &iso) {
  if (iso.size() < 10)
    return "";
  return iso.substr(8, 2) + "/" + iso.substr(5, 2) + "/" + iso.substr(0, 4);
}
} // namespace ReManga
