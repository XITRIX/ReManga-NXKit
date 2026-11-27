#include "MangaDetailsMakeCommentCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsMakeCommentViewModel::makeCell() const {
  return new_shared<MangaDetailsMakeCommentCell>();
}
void MangaDetailsMakeCommentViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &c) {
  std::dynamic_pointer_cast<MangaDetailsMakeCommentCell>(c)->setup(
      std::static_pointer_cast<MangaDetailsMakeCommentViewModel>(
          shared_from_this()));
}
class MangaDetailsMakeCommentCell::Delegates : public UITextViewDelegate {
public:
  std::weak_ptr<MangaDetailsMakeCommentCell> parent;
  void textViewDidChange(const std::shared_ptr<UITextView> &t) override {
    if (auto self = parent.lock(); self && self->viewModel) {
      self->viewModel->commentText.accept(t->text());
      self->invalidateIntrinsicContentSize();
    }
  }
};
MangaDetailsMakeCommentCell::MangaDetailsMakeCommentCell() {
  commentContainer = new_shared<UIView>();
  commentContainer->setBackgroundColor(UIColor::tertiarySystemFill);
  commentContainer->layer()->setCornerRadius(16);
  commentContainer->layer()->setCornerCurve(CALayerCornerCurve::continuous);
  contentView()->addSubview(commentContainer);
  textView = new_shared<UITextView>();
  textView->setFont(UIFont::systemFontOfSize(15));
  textView->setScrollEnabled(false);
  textView->setContentInsetAdjustmentBehavior(
      UIScrollViewContentInsetAdjustmentBehavior::never);
  commentContainer->addSubview(textView);
  placeholderLabel = new_shared<UILabel>();
  placeholderLabel->setText("Написать комментарий");
  placeholderLabel->setFont(UIFont::systemFontOfSize(15));
  placeholderLabel->setTextColor(UIColor::secondaryLabel);
  commentContainer->addSubview(placeholderLabel);
  auto c = UIButtonConfiguration::filledButtonConfiguration();
  c.setButtonSize(UIButtonConfigurationSize::mini);
  c.setImage(UIImage::systemImageNamed("paperplane.fill"));
  sendButton = UIButton::buttonWithConfiguration(c, UIAction("", [] {}));
  commentContainer->addSubview(sendButton);
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak_from_base<MangaDetailsMakeCommentCell>();
  textView->delegate = delegates;
}
void MangaDetailsMakeCommentCell::setup(
    const std::shared_ptr<MangaDetailsMakeCommentViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  disposeBag.push_back(vm->commentText.bind(
      [weak = weak_from_base<MangaDetailsMakeCommentCell>()](const auto &text) {
        if (auto self = weak.lock()) {
          if (self->textView->text() != text)
            self->textView->setText(text);
          self->placeholderLabel->setHidden(!text.empty());
          self->sendButton->setEnabled(!text.empty());
          self->invalidateIntrinsicContentSize();
        }
      }));
}
NXSize MangaDetailsMakeCommentCell::sizeThatFits(NXSize s) {
  const auto m = contentView()->layoutMargins();
  const auto button = sendButton->sizeThatFits({1000, 1000});
  const auto width =
      std::max(0.f, s.width - m.left - m.right - button.width - 32);
  auto text = textView->sizeThatFits({width, 10000});
  return {s.width, std::max(44.f, text.height) + 16};
}
void MangaDetailsMakeCommentCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  commentContainer->setFrame({m.left, 0,
                              std::max(0.f, b.width() - m.left - m.right),
                              std::max(0.f, b.height() - 16)});
  const auto c = commentContainer->bounds();
  const auto button = sendButton->sizeThatFits({1000, 1000});
  sendButton->setFrame({c.width() - 8 - button.width,
                        c.height() - 8 - button.height, button.width,
                        button.height});
  const auto width = std::max(0.f, c.width() - button.width - 32);
  const auto text = textView->sizeThatFits({width, 10000});
  textView->setFrame({8, (c.height() - text.height) / 2, width, text.height});
  const auto ph = placeholderLabel->sizeThatFits({width, 1000});
  placeholderLabel->setFrame(
      {12, (c.height() - ph.height) / 2, std::max(0.f, width - 8), ph.height});
}
} // namespace ReManga
