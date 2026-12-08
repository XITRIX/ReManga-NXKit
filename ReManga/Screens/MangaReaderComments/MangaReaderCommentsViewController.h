#pragma once
#include "Base/BaseViewController.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewLayout.h"
#include "MangaReaderCommentsViewModel.h"
namespace ReManga {
class FlexibleTextView : public NXKit::UITextView {
public:
  NXKit::NXFloat maxHeight = 0;
  NXKit::NXSize sizeThatFits(NXKit::NXSize s) override {
    auto size = UITextView::sizeThatFits(s);
    setScrollEnabled(maxHeight > 0 && size.height > maxHeight);
    if (maxHeight > 0)
      size.height = std::min(size.height, maxHeight);
    return size;
  }
};
class CustomUIView : public NXKit::UIView {};
class MangaReaderCommentsViewController
    : public BaseViewController<MangaReaderCommentsViewModel> {
public:
  explicit MangaReaderCommentsViewController(
      std::shared_ptr<MangaReaderCommentsViewModel> vm)
      : BaseViewController(vm) {
    setTitle(vm->title.value());
  }
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;
  bool isModalInPresentation() const override {
    return textView && textView->isFirstResponder();
  }

private:
  void updateComments(const std::vector<std::shared_ptr<MvvmCollectionSectionModel>> &sections);
  void applyNextCommentBatch();

  class Delegates;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<MvvmCollectionViewDataSource> dataSource;
  std::shared_ptr<NXKit::UICollectionView> collectionView;
  std::shared_ptr<CustomUIView> commentView;
  std::shared_ptr<NXKit::UIView> commentContainer;
  std::shared_ptr<NXKit::BackdropEffectView> effectView;
  std::shared_ptr<FlexibleTextView> textView;
  std::shared_ptr<NXKit::UILabel> placeholderLabel;
  std::shared_ptr<NXKit::UIButton> sendButton;
  std::shared_ptr<MvvmCollectionSectionModel> displayedComments, pendingComments;
  bool commentBatchScheduled = false;
};
} // namespace ReManga
