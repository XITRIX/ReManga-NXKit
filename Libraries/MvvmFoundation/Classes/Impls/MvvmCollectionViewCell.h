#pragma once
#include "MvvmViewModel.h"
#include <UICollectionViewCell.h>
namespace ReManga {
template <class VM>
class MvvmCollectionViewCell : public NXKit::UICollectionViewCell {
public:
  MvvmCollectionViewCell() {
    contentView()->setPreservesSuperviewLayoutMargins(true);
  }
  std::shared_ptr<VM> viewModel;
  DisposeBag disposeBag;
  virtual void setup(const std::shared_ptr<VM> &vm) { viewModel = vm; }
  void prepareForReuse() override {
    NXKit::UICollectionViewCell::prepareForReuse();
    disposeBag.clear();
    viewModel.reset();
  }
};
} // namespace ReManga
