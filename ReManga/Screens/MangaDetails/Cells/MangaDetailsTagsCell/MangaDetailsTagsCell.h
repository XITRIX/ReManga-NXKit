#pragma once
#include "Classes/Impls/MvvmCollectionViewCell.h"
#include "MangaDetailsTagsViewModel.h"
#include "TagListView/TagListView.h"
namespace ReManga {
class MangaDetailsTagsCell
    : public MvvmCollectionViewCell<MangaDetailsTagsViewModel> {
public:
  MangaDetailsTagsCell();
  void setup(const std::shared_ptr<MangaDetailsTagsViewModel> &) override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;
  void layoutSubviews() override;

private:
  std::shared_ptr<TagListView> tagListView;
  bool cropped = false;
  void updateTags();
};
} // namespace ReManga
