#pragma once
#include "Classes/Impls/MvvmCollectionViewCell.h"
#include "MangaReaderLoadNextViewModel.h"
#include <UIKit.h>
namespace ReManga {
class MangaReaderLoadNextCell
    : public MvvmCollectionViewCell<MangaReaderLoadNextViewModel> {
public:
  MangaReaderLoadNextCell();
  void setup(const std::shared_ptr<MangaReaderLoadNextViewModel> &) override;
  void didMoveToSuperview() override;
  void layoutSubviews() override;

private:
  std::shared_ptr<NXKit::UILabel> titleLabel;
  std::weak_ptr<NXKit::UICollectionView> collectionView;
  std::weak_ptr<NXKit::UIPanGestureRecognizer> observedPan;
  std::uint64_t target = 0;
  NXKit::NXFloat bottomConstraint = 0;
  std::string nextText;
  void panGesture(const std::shared_ptr<NXKit::UIGestureRecognizer> &);
};
} // namespace ReManga
