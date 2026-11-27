#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "MangaDetailsMakeCommentViewModel.h"
#include <UITextView.h>
namespace ReManga {
class MangaDetailsMakeCommentCell
    : public MvvmCollectionViewListCell<MangaDetailsMakeCommentViewModel> {
public:
  MangaDetailsMakeCommentCell();
  void
  setup(const std::shared_ptr<MangaDetailsMakeCommentViewModel> &) override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;
  void layoutSubviews() override;

private:
  class Delegates;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<NXKit::UIView> commentContainer;
  std::shared_ptr<NXKit::UITextView> textView;
  std::shared_ptr<NXKit::UILabel> placeholderLabel;
  std::shared_ptr<NXKit::UIButton> sendButton;
};
} // namespace ReManga
