#include "DownloadDetailsViewModel.h"
#include <algorithm>
#include <string_view>
namespace ReManga {
namespace {
// Source KeyPathComparator(.localizedStandard) compares digit runs naturally,
// not as floating-point numbers: chapter 1.10 follows 1.9. Backend numeric
// labels are covered here; general locale-sensitive text collation is pending.
int compareChapterLabels(std::string_view left, std::string_view right) {
  size_t a = 0, b = 0;
  const auto digit = [](char c) { return c >= '0' && c <= '9'; };
  const auto folded = [](unsigned char c) {
    return c >= 'A' && c <= 'Z' ? static_cast<unsigned char>(c + ('a' - 'A'))
                                : c;
  };
  while (a < left.size() && b < right.size()) {
    if (digit(left[a]) && digit(right[b])) {
      auto ae = a, be = b;
      while (ae < left.size() && digit(left[ae]))
        ++ae;
      while (be < right.size() && digit(right[be]))
        ++be;
      while (a + 1 < ae && left[a] == '0')
        ++a;
      while (b + 1 < be && right[b] == '0')
        ++b;
      if (ae - a != be - b)
        return ae - a < be - b ? -1 : 1;
      const auto order =
          left.substr(a, ae - a).compare(right.substr(b, be - b));
      if (order)
        return order < 0 ? -1 : 1;
      a = ae;
      b = be;
      continue;
    }
    const auto ac = folded(static_cast<unsigned char>(left[a++]));
    const auto bc = folded(static_cast<unsigned char>(right[b++]));
    if (ac != bc)
      return ac < bc ? -1 : 1;
  }
  return a == left.size() ? (b == right.size() ? 0 : -1) : 1;
}
} // namespace
void DownloadDetailsViewModel::reload() {
  allChapters.clear();
  auto models = services->downloadedChapters(manga.id);
  std::stable_sort(models.begin(), models.end(),
                   [](const auto &a, const auto &b) {
                     return compareChapterLabels(a.number, b.number) < 0;
                   });
  std::stable_sort(models.begin(), models.end(),
                   [](const auto &a, const auto &b) {
                     return compareChapterLabels(a.tome, b.tome) < 0;
                   });
  std::reverse(models.begin(), models.end());
  auto section = std::make_shared<MvvmCollectionSectionModel>();
  section->id = "Chapters";
  for (auto c : models) {
    auto vm = std::make_shared<DownloadDetailsChapterViewModel>(c);
    allChapters.push_back(vm);
    section->items.push_back(vm);
  }
  items.accept({section});
}
bool DownloadDetailsViewModel::canSelectItem(
    const std::shared_ptr<MvvmViewModel> &vm) const {
  auto c = std::dynamic_pointer_cast<DownloadDetailsChapterViewModel>(vm);
  return c && (!c->progress.value() || c->progress.value() == 1);
}
void DownloadDetailsViewModel::itemSelected(
    const std::shared_ptr<MvvmViewModel> &vm) {
  if (!canSelectItem(vm) || !navigateToReader)
    return;
  std::vector<Chapter> models;
  size_t index = 0;
  for (auto item : allChapters) {
    if (item == vm)
      index = models.size();
    models.push_back(item->model);
  }
  navigateToReader(manga, models, index);
}
void DownloadDetailsViewModel::deleteModel(
    const std::shared_ptr<MvvmViewModel> &vm) {
  if (auto c = std::dynamic_pointer_cast<DownloadDetailsChapterViewModel>(vm)) {
    services->removeDownload(c->model.id);
    reload();
  }
}
} // namespace ReManga
