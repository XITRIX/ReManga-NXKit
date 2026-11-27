#include "DownloadsViewModel.h"
namespace ReManga {
void DownloadsViewModel::deleteModel(
    const std::shared_ptr<MvvmViewModel> &model) {
  if (auto vm = std::dynamic_pointer_cast<DownloadsMangaViewModel>(model)) {
    for (const auto &chapter : services->downloadedChapters(vm->model.id))
      services->removeDownload(chapter.id);
    reload();
  }
}
void DownloadsViewModel::reload() {
  auto section = std::make_shared<MvvmCollectionSectionModel>();
  section->id = "Downloads";
  section->style = MvvmCollectionSectionModel::Style::plain;
  for (const auto &manga : services->downloads())
    section->items.push_back(
        std::make_shared<DownloadsMangaViewModel>(services, manga));
  items.accept({section});
}
void DownloadsViewModel::itemSelected(
    const std::shared_ptr<MvvmViewModel> &model) {
  if (auto vm = std::dynamic_pointer_cast<DownloadsMangaViewModel>(model);
      vm && navigateToDetails)
    navigateToDetails(vm->model);
}
} // namespace ReManga
