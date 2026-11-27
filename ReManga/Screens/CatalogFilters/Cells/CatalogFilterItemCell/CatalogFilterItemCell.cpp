#include "CatalogFilterItemCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
CatalogFilterItemViewModel::makeCell() const {
  return new_shared<CatalogFilterItemCell>();
}
void CatalogFilterItemViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<CatalogFilterItemCell>(cell)->setup(
      std::static_pointer_cast<CatalogFilterItemViewModel>(shared_from_this()));
}
void CatalogFilterItemCell::setup(
    const std::shared_ptr<CatalogFilterItemViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  disposeBag.push_back(vm->title.bind(
      [weak = weak_from_base<CatalogFilterItemCell>()](const auto &text) {
        if (auto self = weak.lock()) {
          auto configuration = self->contentConfiguration().value_or(
              self->defaultContentConfiguration());
          configuration.text = text;
          self->setContentConfiguration(configuration);
        }
      }));
}
} // namespace ReManga
