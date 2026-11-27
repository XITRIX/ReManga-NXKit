#include "HistoryViewModel.h"
namespace ReManga {
void HistoryViewModel::deleteModel(
    const std::shared_ptr<MvvmViewModel> &model) {
  if (auto vm = std::dynamic_pointer_cast<HistoryMangaItemViewModel>(model)) {
    services->removeHistory(vm->model.manga.id);
    reload();
  }
}
void HistoryViewModel::reload() {
  auto section = std::make_shared<MvvmCollectionSectionModel>();
  section->id = "History";
  section->style = MvvmCollectionSectionModel::Style::plain;
  for (const auto &reading : services->history()) {
    auto vm = std::make_shared<HistoryMangaItemViewModel>(services, reading);
    auto weak = std::weak_ptr<HistoryViewModel>(
        std::static_pointer_cast<HistoryViewModel>(shared_from_this()));
    vm->continueReadingAction =
        [weak, reading, item = std::weak_ptr<HistoryMangaItemViewModel>(vm)] {
          if (auto self = weak.lock(); self && self->continueReading) {
            self->activeContinueItem = item;
            if (auto row = item.lock())
              row->continueButtonLoading.accept(true);
            self->continueReading(reading);
          }
        };
    section->items.push_back(vm);
  }
  sections.accept({section});
}
void HistoryViewModel::itemSelected(
    const std::shared_ptr<MvvmViewModel> &model) {
  if (auto vm = std::dynamic_pointer_cast<HistoryMangaItemViewModel>(model);
      vm && navigateToDetails)
    navigateToDetails(vm->model.manga);
}
} // namespace ReManga
