#pragma once
#include "Utils/Binding/BehaviorRelay.h"
#include <UICollectionView.h>
#include <string>
namespace ReManga {
// C++ translation of the reference dependency's cell resolution/binding role.
// Controller view models have no cell registration. Collection item subclasses
// provide these hooks instead of the Swift container's runtime type lookup.
class MvvmViewModel : public std::enable_shared_from_this<MvvmViewModel> {
public:
  virtual ~MvvmViewModel() = default;
  BehaviorRelay<std::string> title{std::string{}};
  DisposeBag disposeBag;
  virtual bool canBeSelected() const { return false; }
  virtual std::string reusableId() const { return {}; }
  virtual std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const {
    throw std::logic_error("No cell registered for controller view model");
  }
  virtual void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) {
    throw std::logic_error("No cell binding registered");
  }
};
} // namespace ReManga
