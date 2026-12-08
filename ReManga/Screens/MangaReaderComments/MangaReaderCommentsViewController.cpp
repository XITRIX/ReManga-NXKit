#include "MangaReaderCommentsViewController.h"
#include "Utils/Extensions/UIViewController+Extensions.h"
#include <DispatchQueue.h>
#include <map>
using namespace NXKit;
namespace ReManga {
namespace {
class ReaderCommentsLayout final : public MvvmCollectionViewLayout {
public:
  explicit ReaderCommentsLayout(const std::shared_ptr<MvvmCollectionViewDataSource>& source)
      : MvvmCollectionViewLayout(source), _source(source) {}

  void prepareLayout() override {
    std::erase_if(_heights, [](const auto& entry) { return entry.first.expired(); });
    MvvmCollectionViewLayout::prepareLayout();
  }

protected:
  UICollectionViewLayoutAttributes fittingAttributesForItem(
      UICollectionView& view, IndexPath path, NXFloat width) override {
    const auto traits = view.traitCollection();
    if (_width != width || _traits != traits) {
      _heights.clear();
      _width = width;
      _traits = traits;
    }
    const auto source = _source.lock();
    const auto item = source ? source->itemIdentifierForIndexPath(path) : std::nullopt;
    if (!item) return MvvmCollectionViewLayout::fittingAttributesForItem(view, path, width);
    // Paging and expanding a thread preserve existing view models. Their
    // text, reply count and nesting depth fix row height at a given width.
    const std::weak_ptr<MvvmViewModel> identity = *item;
    if (const auto cached = _heights.find(identity); cached != _heights.end())
      return {path, {{}, {width, cached->second}}};
    const auto measured = MvvmCollectionViewLayout::fittingAttributesForItem(view, path, width);
    _heights.emplace(identity, measured.frame.height());
    return measured;
  }

private:
  std::weak_ptr<MvvmCollectionViewDataSource> _source;
  std::map<std::weak_ptr<MvvmViewModel>, NXFloat, std::owner_less<>> _heights;
  std::shared_ptr<UITraitCollection> _traits;
  NXFloat _width = 0;
};
}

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
  collectionView->setAllowsFocus(false);
  view()->addSubview(collectionView);
  setContentScrollView(collectionView);
  dataSource = std::make_shared<MvvmCollectionViewDataSource>(collectionView);
  collectionView->dataSource = dataSource;
  collectionView->setCollectionViewLayout(
      std::make_shared<ReaderCommentsLayout>(dataSource));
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
      self->updateComments(items);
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
void MangaReaderCommentsViewController::updateComments(
    const std::vector<std::shared_ptr<MvvmCollectionSectionModel>> &sections) {
  const auto section = sections.size() == 1 ? sections.front() : nullptr;
  const auto displayed = displayedComments ? displayedComments->items.size() : 0;
  const auto isAppend = section &&
      (!displayedComments ||
       (displayedComments->id == section->id &&
        displayed < section->items.size() &&
        std::equal(displayedComments->items.begin(), displayedComments->items.end(),
                   section->items.begin()))) &&
      std::all_of(section->items.begin() + displayed, section->items.end(),
                  [](const auto &item) {
                    const auto comment = std::dynamic_pointer_cast<MangaDetailsCommentViewModel>(item);
                    return comment && comment->model.hierarchy == 0;
                  });
  if (!isAppend) {
    pendingComments.reset();
    displayedComments = section;
    dataSource->applyModels(sections);
    return;
  }
  pendingComments = section;
  if (!commentBatchScheduled) applyNextCommentBatch();
}
void MangaReaderCommentsViewController::applyNextCommentBatch() {
  if (!pendingComments) return;
  // Give layout and input a chance to run between groups of new rows.
  constexpr std::size_t rowsPerBatch = 2;
  const auto displayed = displayedComments ? displayedComments->items.size() : 0;
  const auto end = std::min(pendingComments->items.size(), displayed + rowsPerBatch);
  const bool appending = bool(displayedComments);
  if (end == pendingComments->items.size()) {
    displayedComments = std::move(pendingComments);
  } else {
    const auto &section = *pendingComments;
    displayedComments = std::make_shared<MvvmCollectionSectionModel>(
        MvvmCollectionSectionModel{section.id, section.header, section.style,
          section.showsSeparators, section.backgroundColor,
          {section.items.begin(), section.items.begin() + end}});
  }
  if (appending)
    dataSource->appendModels({displayedComments->items.begin() + displayed,
                              displayedComments->items.end()});
  else
    dataSource->applyModels({displayedComments});
  if (pendingComments) {
    commentBatchScheduled = true;
    DispatchQueue::main()->asyncAfter(.020, [weak = weak_from_base<MangaReaderCommentsViewController>()] {
      if (auto self = weak.lock()) {
        self->commentBatchScheduled = false;
        self->applyNextCommentBatch();
      }
    });
  }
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
