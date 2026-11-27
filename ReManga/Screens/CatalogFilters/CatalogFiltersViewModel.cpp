#include "CatalogFiltersViewModel.h"
namespace ReManga {
void CatalogFiltersViewModel::reload() {
  state.accept({ViewModelState::Kind::loading});
  auto weak = std::weak_ptr<CatalogFiltersViewModel>(
      std::static_pointer_cast<CatalogFiltersViewModel>(shared_from_this()));
  services->tags([weak](auto result) {
    if (auto self = weak.lock()) {
      if (!result) {
        self->state.accept({ViewModelState::Kind::error, result.error, [weak] {
                              if (auto self = weak.lock())
                                self->reload();
                            }});
        return;
      }
      std::vector<std::shared_ptr<MvvmCollectionSectionModel>> sections;
      for (const auto &[kind, title] :
           std::vector<std::pair<std::string, std::string>>{
               {"categories", "Теги"},
               {"types", "Типы"},
               {"genres", "Жанры"},
               {"status", "Статус проекта"},
               {"age_limit", "Возростной рейтинг"}}) {
        auto section = std::make_shared<MvvmCollectionSectionModel>();
        section->id = kind;
        section->header = title;
        section->style = MvvmCollectionSectionModel::Style::sidebar;
        for (const auto &tag : result.value)
          if (tag.kind == kind)
            section->items.push_back(
                std::make_shared<CatalogFilterItemViewModel>(tag));
        if (!section->items.empty())
          sections.push_back(section);
      }
      self->sections.accept(std::move(sections));
      self->findSelectedFilters();
      self->state.accept({});
    }
  });
}
void CatalogFiltersViewModel::findSelectedFilters() {
  std::vector<NXKit::IndexPath> selected;
  for (size_t s = 0; s < sections.value().size(); ++s)
    for (size_t i = 0; i < sections.value()[s]->items.size(); ++i) {
      auto vm = std::dynamic_pointer_cast<CatalogFilterItemViewModel>(
          sections.value()[s]->items[i]);
      if (std::any_of(filters.value().begin(), filters.value().end(),
                      [&](const Tag &tag) {
                        return tag.id == vm->tag.id && tag.kind == vm->tag.kind;
                      }))
        selected.emplace_back(int(i) + 1, int(s));
    }
  selectedItems.accept(std::move(selected));
}
void CatalogFiltersViewModel::applySelection(
    const std::vector<NXKit::IndexPath> &paths) {
  if (sections.value().empty())
    return;
  std::vector<Tag> values;
  for (auto path : paths) {
    if (path.section() < 0 ||
        size_t(path.section()) >= sections.value().size() || path.item() < 1 ||
        size_t(path.item()) > sections.value()[path.section()]->items.size())
      continue;
    auto vm = std::dynamic_pointer_cast<CatalogFilterItemViewModel>(
        sections.value()[path.section()]->items[path.item() - 1]);
    values.push_back(vm->tag);
  }
  filters.accept(std::move(values));
  selectedItems.accept(paths);
}
void CatalogFiltersViewModel::clearFilters() {
  selectedItems.accept({});
  filters.accept({});
  if (deselectAll)
    deselectAll();
}
} // namespace ReManga
