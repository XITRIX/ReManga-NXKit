#pragma once

#include <algorithm>
#include <filesystem>
#include <vector>

namespace ReManga {

// Only payloads count towards the budget. The URL sidecar and temporary
// writes have extensions and must never be selected independently.
template <class LoadPinned>
void trimImageCache(const std::filesystem::path &directory, std::uintmax_t budget,
                    LoadPinned loadPinned) {
  namespace fs = std::filesystem;
  struct Entry {
    fs::path path;
    std::uintmax_t bytes;
    fs::file_time_type modified;
  };
  std::vector<Entry> files;
  std::uintmax_t total = 0;
  for (const auto &entry : fs::directory_iterator(directory)) {
    if (entry.path().has_extension() || !entry.is_regular_file())
      continue;
    const auto bytes = entry.file_size();
    files.push_back({entry.path(), bytes, {}});
    total += bytes;
  }
  if (total <= budget)
    return;

  const auto pinned = loadPinned();
  std::erase_if(files, [&](const Entry &file) {
    return pinned.contains(file.path.filename().string());
  });
  for (auto &file : files)
    file.modified = fs::last_write_time(file.path);
  std::sort(files.begin(), files.end(), [](const Entry &a, const Entry &b) {
    return a.modified < b.modified;
  });
  for (const auto &file : files) {
    if (total <= budget)
      break;
    if (fs::remove(file.path)) {
      total -= file.bytes;
      fs::remove(file.path.string() + ".json");
    }
  }
}

} // namespace ReManga
