#include "MangaReaderCommentsViewModel.h"
namespace ReManga {
void MangaReaderCommentsViewModel::binding() {
  auto weak = std::weak_ptr<MangaReaderCommentsViewModel>(
      std::static_pointer_cast<MangaReaderCommentsViewModel>(
          shared_from_this()));
  disposeBag.push_back(commentVMs.bind([weak](const auto &comments) {
    if (auto self = weak.lock()) {
      for (auto vm : comments)
        vm->expandedChanged = [weak] {
          if (auto self = weak.lock())
            self->reload();
        };
      self->reload();
    }
  }));
}
void MangaReaderCommentsViewModel::reload() {
  auto section = std::make_shared<MvvmCollectionSectionModel>();
  section->id = "Comments";
  section->showsSeparators = false;
  for (auto vm : commentVMs.value())
    for (auto child : vm->allExpandedChildren())
      section->items.push_back(child);
  items.accept({section});
}
} // namespace ReManga
