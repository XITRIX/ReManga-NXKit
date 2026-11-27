#include "CatalogFilterHeaderCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
CatalogFilterHeaderViewModel::makeCell() const {
  return new_shared<CatalogFilterHeaderCell>();
}
void CatalogFilterHeaderViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  std::dynamic_pointer_cast<CatalogFilterHeaderCell>(cell)->setup(
      std::static_pointer_cast<CatalogFilterHeaderViewModel>(
          shared_from_this()));
}
void CatalogFilterHeaderCell::setup(
    const std::shared_ptr<CatalogFilterHeaderViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  disposeBag.push_back(vm->title.bind(
      [weak = weak_from_base<CatalogFilterHeaderCell>()](const auto &text) {
        if (auto self = weak.lock()) {
          auto configuration = self->contentConfiguration().value_or(
              self->defaultContentConfiguration());
          configuration.text = text;
          self->setContentConfiguration(configuration);
        }
      }));
}
} // namespace ReManga
