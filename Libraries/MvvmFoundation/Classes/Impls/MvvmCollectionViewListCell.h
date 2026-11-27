#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include <UICollectionViewListCell.h>
namespace ReManga {
template <class VM>
class MvvmCollectionViewListCell : public NXKit::UICollectionViewListCell {
public:
  std::shared_ptr<VM> viewModel;
  DisposeBag disposeBag;
  virtual void setup(const std::shared_ptr<VM> &model) { viewModel = model; }
  void prepareForReuse() override {
    NXKit::UICollectionViewListCell::prepareForReuse();
    disposeBag.clear();
    viewModel.reset();
  }
};
} // namespace ReManga
