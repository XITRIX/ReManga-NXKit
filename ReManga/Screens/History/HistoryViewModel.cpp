#include "HistoryViewModel.h"
#include <algorithm>
#include <unordered_map>
namespace ReManga {
bool HistoryViewModel::deleteModel(
    const std::shared_ptr<MvvmViewModel> &model) {
  if (auto vm = std::dynamic_pointer_cast<HistoryMangaItemViewModel>(model)) {
    const auto &id = vm->model.manga.id;
    if (id.empty() || !services->reading(id))
      return false;
    auto current = sections.value();
    if (current.empty())
      return false;
    auto &items = current.front()->items;
    auto it = std::find(items.begin(), items.end(), model);
    if (it == items.end())
      return false;
    services->removeHistory(id);
    // The diffable source identifies sections and rows by their view models.
    items.erase(it);
    sections.accept(std::move(current));
    return true;
  }
  return false;
}
void HistoryViewModel::reload() {
  const auto &current = sections.value();
  auto section = current.empty()
                     ? std::make_shared<MvvmCollectionSectionModel>()
                     : current.front();
  section->id = "History";
  section->style = MvvmCollectionSectionModel::Style::plain;
  std::unordered_map<std::string, std::shared_ptr<HistoryMangaItemViewModel>>
      existing;
  for (auto &item : section->items)
    if (auto vm = std::dynamic_pointer_cast<HistoryMangaItemViewModel>(item))
      existing.emplace(vm->model.manga.id, vm);

  std::vector<std::shared_ptr<MvvmViewModel>> items;
  for (const auto &reading : services->history()) {
    if (auto it = existing.find(reading.manga.id); it != existing.end()) {
      auto &prior = it->second->model;
      if (prior.manga.title == reading.manga.title &&
          prior.manga.cover == reading.manga.cover &&
          prior.chapter.tome == reading.chapter.tome &&
          prior.chapter.number == reading.chapter.number) {
        prior = reading;
        items.push_back(it->second);
        continue;
      }
    }
    auto vm = std::make_shared<HistoryMangaItemViewModel>(services, reading);
    auto weak = std::weak_ptr<HistoryViewModel>(
        std::static_pointer_cast<HistoryViewModel>(shared_from_this()));
    vm->continueReadingAction =
        [weak, item = std::weak_ptr<HistoryMangaItemViewModel>(vm)] {
          auto self = weak.lock();
          auto row = item.lock();
          if (self && row && self->continueReading) {
            self->activeContinueItem = row;
            row->continueButtonLoading.accept(true);
            self->continueReading(row->model);
          }
        };
    items.push_back(vm);
  }
  if (!current.empty() && items == section->items)
    return;
  section->items = std::move(items);
  sections.accept({section});
}
void HistoryViewModel::itemSelected(
    const std::shared_ptr<MvvmViewModel> &model) {
  if (auto vm = std::dynamic_pointer_cast<HistoryMangaItemViewModel>(model);
      vm && navigateToDetails)
    navigateToDetails(vm->model.manga);
}
} // namespace ReManga
