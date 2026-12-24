#include "MangaReaderCommentsViewController.h"
#include "Utils/Extensions/UIViewController+Extensions.h"
#include <DispatchQueue.h>
#include <map>
using namespace NXKit;
namespace ReManga {
namespace {
std::shared_ptr<MvvmCollectionSectionModel> commentPrefix(
    const MvvmCollectionSectionModel& section, std::size_t count) {
  return std::make_shared<MvvmCollectionSectionModel>(
      MvvmCollectionSectionModel{section.id, section.header, section.style,
        section.showsSeparators, section.backgroundColor,
        {section.items.begin(), section.items.begin() + count}});
}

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

class MangaReaderCommentsViewController::Delegates : public UITextViewDelegate, public UICollectionViewDelegate {
public:
  std::weak_ptr<MangaReaderCommentsViewController> parent;
  void scrollViewDidScroll(std::shared_ptr<UIScrollView>) override {
    if (auto self = parent.lock()) self->scheduleCommentBatch();
  }
  void textViewDidChange(const std::shared_ptr<UITextView> &text) override {
    if (auto self = parent.lock())
      self->viewModel->commentText.accept(text->text());
  }
};
void MangaReaderCommentsViewController::viewDidLoad() {
  auto weak = weak_from_base<MangaReaderCommentsViewController>();
  collectionView = new_shared<UICollectionView>(
      NXRect{}, std::make_shared<UICollectionViewFlowLayout>());
  collectionView->setAllowsFocus(false);
  collectionView->setAlwaysBounceVertical(true);
  collectionView->setKeyboardDismissMode(UIScrollViewKeyboardDismissMode::interactive);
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
  textView = new_shared<UITextView>();
  textView->setFont(UIFont::systemFontOfSize(15));
  textView->setContentInsetAdjustmentBehavior(
      UIScrollViewContentInsetAdjustmentBehavior::never);
  commentContainer->addSubview(textView);
  placeholderLabel = new_shared<UILabel>();
  placeholderLabel->setUserInteractionEnabled(false);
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
  collectionView->delegate = delegates;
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
      // Lay out the new lines and caret together, including after clearing a draft.
      self->view()->setNeedsLayout();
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
    // Expanding a reply can replace rows inside the loaded prefix. Keep
    // the remaining offscreen comments deferred across that replacement.
    if (section && pendingComments && displayed && displayed < section->items.size()) {
      pendingComments = section;
      displayedComments = commentPrefix(*section, displayed);
      dataSource->applyModels({displayedComments});
      scheduleCommentBatch();
      return;
    }
    pendingComments.reset();
    displayedComments = section;
    dataSource->applyModels(sections);
    return;
  }
  pendingComments = section;
  if (!displayed) applyNextCommentBatch();
  else scheduleCommentBatch();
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
    displayedComments = commentPrefix(*pendingComments, end);
  }
  if (appending)
    dataSource->appendModels({displayedComments->items.begin() + displayed,
                              displayedComments->items.end()});
  else
    dataSource->applyModels({displayedComments});
  scheduleCommentBatch();
}
void MangaReaderCommentsViewController::scheduleCommentBatch() {
  if (!pendingComments || commentBatchScheduled) return;
  // Collection layout preloads one viewport past the visible rows. Keep
  // another viewport ready for a fling or a change to the larger detent.
  const auto viewport = collectionView->bounds();
  if (collectionView->contentSize().height > viewport.maxY() + 2 * viewport.height()) return;
  commentBatchScheduled = true;
  DispatchQueue::main()->asyncAfter(.020, [weak = weak_from_base<MangaReaderCommentsViewController>()] {
    if (auto self = weak.lock()) {
      self->commentBatchScheduled = false;
      self->applyNextCommentBatch();
    }
  });
}
void MangaReaderCommentsViewController::viewDidLayoutSubviews() {
  const auto b = view()->bounds();
  const auto bottom = view()->keyboardLayoutGuide()->layoutFrame().height();
  collectionView->setFrame(b);
  const auto margins = commentView->layoutMargins();
  const auto button = sendButton->sizeThatFits({b.width(), 1000});
  const auto width = std::max(0.f, b.width() - margins.left - margins.right);
  constexpr NXFloat minimumHeight = 44, maximumHeight = 90;
  const auto ph = placeholderLabel->sizeThatFits({width, 1000});
  const auto padding = std::max(0.f, (minimumHeight - ph.height) / 2);
  textView->setTextContainerInset({padding, 8, padding, button.width + 24});
  const auto fitted = textView->sizeThatFits({width, 10000}).height;
  const auto height = std::clamp(fitted, minimumHeight, maximumHeight);
  textView->setScrollEnabled(fitted > maximumHeight);
  commentView->setFrame({0, b.height() - bottom - height - 16, b.width(),
                         bottom + height + 16});
  effectView->setFrame(commentView->bounds());
  commentContainer->setFrame({margins.left, 8, width, height});
  // Keep the whole field tappable. The send button remains above the editor.
  textView->setFrame(commentContainer->bounds());
  if (fitted <= maximumHeight && textView->contentOffset() != NXPoint{})
    textView->setContentOffset({}, false);
  placeholderLabel->setFrame(
      {12, (height - ph.height) / 2, std::max(0.f, width - 24), ph.height});
  sendButton->setFrame({width - 8 - button.width, height - 8 - button.height,
                        button.width, button.height});
  collectionView->setContentInset(
      {0, 0, height + std::max(bottom, collectionView->layoutMargins().bottom), 0});
  auto indicatorInsets = collectionView->verticalScrollIndicatorInsets();
  indicatorInsets.bottom = collectionView->contentInset().bottom;
  collectionView->setVerticalScrollIndicatorInsets(indicatorInsets);
  textView->setVerticalScrollIndicatorInsets({6, 0, 6, -.5f});
  BaseViewController::viewDidLayoutSubviews();
  scheduleCommentBatch();
}
} // namespace ReManga
