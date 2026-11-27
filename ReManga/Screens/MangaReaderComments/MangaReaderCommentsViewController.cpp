#include "MangaReaderCommentsViewController.h"
#include "Utils/Extensions/UIViewController+Extensions.h"
using namespace NXKit;
namespace ReManga {
class MangaReaderCommentsViewController::Delegates : public UITextViewDelegate {
public:
  std::weak_ptr<MangaReaderCommentsViewController> parent;
  void textViewDidChange(const std::shared_ptr<UITextView> &text) override {
    if (auto self = parent.lock()) {
      self->viewModel->commentText.accept(text->text());
      text->invalidateIntrinsicContentSize();
      UIView::animate(.2, [weak = parent] {
        if (auto self = weak.lock()) {
          self->view()->setNeedsLayout();
          self->view()->layoutIfNeeded();
        }
      });
    }
  }
};
void MangaReaderCommentsViewController::viewDidLoad() {
  auto weak = weak_from_base<MangaReaderCommentsViewController>();
  collectionView = new_shared<UICollectionView>(
      NXRect{}, std::make_shared<UICollectionViewFlowLayout>());
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  dataSource = std::make_shared<MvvmCollectionViewDataSource>(collectionView);
  collectionView->dataSource = dataSource;
  collectionView->setCollectionViewLayout(
      std::make_shared<MvvmCollectionViewLayout>(dataSource));
  commentView = new_shared<CustomUIView>();
  view()->addSubview(commentView);
  UIGlassEffect effect;
  effectView = new_shared<BackdropEffectView>(effect);
  commentView->addSubview(effectView);
  commentContainer = new_shared<UIView>();
  commentContainer->setBackgroundColor(UIColor::tertiarySystemFill);
  commentContainer->layer()->setCornerRadius(16);
  commentContainer->layer()->setCornerCurve(CALayerCornerCurve::continuous);
  commentView->addSubview(commentContainer);
  textView = new_shared<FlexibleTextView>();
  textView->maxHeight = 90;
  textView->setFont(UIFont::systemFontOfSize(15));
  textView->setContentInsetAdjustmentBehavior(
      UIScrollViewContentInsetAdjustmentBehavior::never);
  commentContainer->addSubview(textView);
  placeholderLabel = new_shared<UILabel>();
  placeholderLabel->setText("Написать комментарий");
  placeholderLabel->setFont(UIFont::systemFontOfSize(15));
  placeholderLabel->setTextColor(UIColor::secondaryLabel);
  commentContainer->addSubview(placeholderLabel);
  auto config = UIButtonConfiguration::filledButtonConfiguration();
  config.setButtonSize(UIButtonConfigurationSize::mini);
  config.setImage(UIImage::systemImageNamed("paperplane.fill"));
  sendButton = UIButton::buttonWithConfiguration(config, UIAction("", [] {}));
  commentContainer->addSubview(sendButton);
  delegates = std::make_shared<Delegates>();
  delegates->parent = weak;
  textView->delegate = delegates;
  auto dismiss = std::make_shared<UIBarButtonItem>(
      UIBarButtonSystemItem::close, UIAction("", [weak] {
        if (auto self = weak.lock())
          self->dismiss(true);
      }));
  navigationItem()->setTrailingItemGroups(
      {UIBarButtonItemGroup::fixedGroup({dismiss})});
  disposeBag.push_back(viewModel->items.bind([weak](const auto &items) {
    if (auto self = weak.lock())
      self->dataSource->applyModels(items);
  }));
  disposeBag.push_back(viewModel->commentText.bind([weak](const auto &text) {
    if (auto self = weak.lock()) {
      if (self->textView->text() != text)
        self->textView->setText(text);
      self->placeholderLabel->setHidden(!text.empty());
      self->sendButton->setEnabled(!text.empty());
    }
  }));
  BaseViewController::viewDidLoad();
  applyBottomSheetDetents(shared_from_this());
  // The modern source sheet supplies the material behind transparent content.
  view()->setBackgroundColor(std::nullopt);
  collectionView->setBackgroundColor(std::nullopt);
  viewModel->binding();
}
void MangaReaderCommentsViewController::viewDidLayoutSubviews() {
  const auto b = view()->bounds();
  const auto safe = view()->safeAreaInsets();
  collectionView->setFrame(b);
  const auto margins = commentView->layoutMargins();
  const auto button = sendButton->sizeThatFits({b.width(), 1000});
  const auto width = std::max(0.f, b.width() - margins.left - margins.right);
  textView->setContentInset({0, 8, 0, button.width + 24});
  auto text = textView->sizeThatFits({width, 10000});
  const auto height = std::max(44.f, text.height);
  commentView->setFrame({0, b.height() - safe.bottom - height - 16, b.width(),
                         safe.bottom + height + 16});
  effectView->setFrame(commentView->bounds());
  commentContainer->setFrame({margins.left, 8, width, height});
  textView->setFrame({0, (height - text.height) / 2, width, text.height});
  const auto ph = placeholderLabel->sizeThatFits({width, 1000});
  placeholderLabel->setFrame(
      {12, (height - ph.height) / 2, std::max(0.f, width - 24), ph.height});
  sendButton->setFrame({width - 8 - button.width, height - 8 - button.height,
                        button.width, button.height});
  collectionView->setContentInset(
      {0, 0, height + collectionView->layoutMargins().bottom, 0});
  auto indicatorInsets = collectionView->verticalScrollIndicatorInsets();
  indicatorInsets.bottom = collectionView->contentInset().bottom;
  collectionView->setVerticalScrollIndicatorInsets(indicatorInsets);
  textView->setVerticalScrollIndicatorInsets({6, 0, 6, -.5f});
  BaseViewController::viewDidLayoutSubviews();
}
} // namespace ReManga
