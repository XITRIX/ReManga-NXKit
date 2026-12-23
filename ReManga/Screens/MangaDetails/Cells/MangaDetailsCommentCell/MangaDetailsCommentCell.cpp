#include "MangaDetailsCommentCell.h"
#include "Utils/Extensions/Date+Extensions.h"
#include "Utils/Extensions/String+Extensions.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
MangaDetailsCommentViewModel::makeCell() const {
  return new_shared<MangaDetailsCommentCell>();
}
void MangaDetailsCommentViewModel::setupCell(
    const std::shared_ptr<UICollectionViewCell> &c) {
  std::dynamic_pointer_cast<MangaDetailsCommentCell>(c)->setup(
      std::static_pointer_cast<MangaDetailsCommentViewModel>(
          shared_from_this()));
}
void MangaDetailsCommentViewModel::vote(bool like) {
  if (state.value().kind == ViewModelState::Kind::loading)
    return;
  state.accept({ViewModelState::Kind::loading});
  auto weak = std::weak_ptr<MangaDetailsCommentViewModel>(
      std::static_pointer_cast<MangaDetailsCommentViewModel>(shared_from_this()));
  services->voteComment(model.id, like, [weak, like](auto result) {
    if (auto self = weak.lock()) {
      if (!result) {
        self->state.accept({ViewModelState::Kind::error, result.error});
        return;
      }
      auto &comment = self->model;
      if (comment.isLiked)
        comment.score -= *comment.isLiked ? 1 : -1;
      if (comment.isLiked == like)
        comment.isLiked.reset();
      else {
        comment.isLiked = like;
        comment.score += like ? 1 : -1;
      }
      self->state.accept({});
    }
  });
}
void MangaDetailsCommentViewModel::toggleReplies() {
  if (repliesLoading.value())
    return;
  if (!isExpanded.value() && model.childrenCount && !children.size()) {
    repliesLoading.accept(true);
    loadReplies(1);
    return;
  }
  isExpanded.accept(!isExpanded.value());
  if (expandedChanged)
    expandedChanged();
}
void MangaDetailsCommentViewModel::loadReplies(int page) {
  auto weak = std::weak_ptr<MangaDetailsCommentViewModel>(
      std::static_pointer_cast<MangaDetailsCommentViewModel>(
          shared_from_this()));
  services->commentReplies(
      model.id,
      [weak, page](auto r) {
        if (auto self = weak.lock()) {
          if (!r) {
            self->repliesLoading.accept(false);
            self->state.accept({ViewModelState::Kind::error, r.error});
            return;
          }
          for (auto c : r.value) {
            c.hierarchy = self->model.hierarchy + 1;
            auto child = std::make_shared<MangaDetailsCommentViewModel>(
                c, self->services);
            child->expandedChanged = self->expandedChanged;
            self->children.push_back(child);
          }
          if (r.value.size() == 20) {
            self->loadReplies(page + 1);
            return;
          }
          self->repliesLoading.accept(false);
          self->isExpanded.accept(true);
          if (self->expandedChanged)
            self->expandedChanged();
        }
      },
      page);
}
std::vector<std::shared_ptr<MangaDetailsCommentViewModel>>
MangaDetailsCommentViewModel::allExpandedChildren() {
  std::vector<std::shared_ptr<MangaDetailsCommentViewModel>> result{
      std::static_pointer_cast<MangaDetailsCommentViewModel>(
          shared_from_this())};
  if (isExpanded.value())
    for (auto child : children) {
      auto nested = child->allExpandedChildren();
      result.insert(result.end(), nested.begin(), nested.end());
    }
  return result;
}
MangaDetailsCommentCell::MangaDetailsCommentCell() {
  nameLabel = new_shared<UILabel>();
  nameLabel->setFont(UIFont::systemFontOfSize(15, UIFontWeightSemibold));
  dateLabel = new_shared<UILabel>();
  dateLabel->setFont(UIFont::systemFontOfSize(13));
  dateLabel->setTextColor(UIColor::secondaryLabel);
  textLabel = new_shared<UILabel>();
  textLabel->setFont(UIFont::systemFontOfSize(15));
  textLabel->setNumberOfLines(0);
  scoreLabel = new_shared<UILabel>();
  scoreLabel->setFont(UIFont::systemFontOfSize(17, UIFontWeightSemibold));
  imageView = new_shared<UIImageView>();
  imageView->setContentMode(UIViewContentMode::scaleAspectFill);
  imageView->setClipsToBounds(true);
  imageView->setBackgroundColor(UIColor::secondarySystemBackground);
  imageView->layer()->setCornerRadius(12);
  messageContainer = new_shared<UIView>();
  messageContainer->setBackgroundColor(UIColor::tertiarySystemFill);
  messageContainer->setCornerConfiguration(UICornerConfiguration::corners(
      std::nullopt, UICornerRadius::fixed(16), UICornerRadius::fixed(16),
      UICornerRadius::fixed(16)));
  pinImageView =
      new_shared<UIImageView>(UIImage::systemImageNamed("pin.circle.fill"));
  activityView = new_shared<UIActivityIndicatorView>();
  repliesActivityView = new_shared<UIActivityIndicatorView>();
  auto make = [&](std::string image, std::function<void()> action) {
    auto c = UIButtonConfiguration::tintedButtonConfiguration();
    c.setButtonSize(UIButtonConfigurationSize::mini);
    if (!image.empty())
      c.setImage(UIImage::systemImageNamed(image));
    return UIButton::buttonWithConfiguration(c, UIAction("", action));
  };
  auto weak = weak_from_base<MangaDetailsCommentCell>();
  likeButton = make("chevron.up", [weak] {
    if (auto self = weak.lock(); self && self->viewModel)
      self->viewModel->vote(true);
  });
  dislikeButton = make("chevron.down", [weak] {
    if (auto self = weak.lock(); self && self->viewModel)
      self->viewModel->vote(false);
  });
  replyButton = make("arrowshape.turn.up.left", [] {});
  repliesButton = make("", [weak] {
    if (auto self = weak.lock(); self && self->viewModel)
      self->viewModel->toggleReplies();
  });
  for (auto v : std::vector<std::shared_ptr<UIView>>{
           imageView, pinImageView, activityView, messageContainer, likeButton,
           dislikeButton, scoreLabel, replyButton, repliesButton,
           repliesActivityView})
    contentView()->addSubview(v);
  for (auto v : {nameLabel, dateLabel, textLabel})
    messageContainer->addSubview(v);
}
void MangaDetailsCommentCell::applyVote() {
  const auto &m = viewModel->model;
  scoreLabel->setText(std::to_string(m.score));
  for (auto pair : std::vector<std::pair<std::shared_ptr<UIButton>, bool>>{
           {likeButton, m.isLiked == true},
           {dislikeButton, m.isLiked == false}}) {
    auto c = pair.second ? UIButtonConfiguration::filledButtonConfiguration()
                         : UIButtonConfiguration::tintedButtonConfiguration();
    c.setButtonSize(UIButtonConfigurationSize::mini);
    c.setImage(UIImage::systemImageNamed(
        pair.first == likeButton ? "chevron.up" : "chevron.down"));
    pair.first->setConfiguration(c);
  }
  setNeedsLayout();
}
void MangaDetailsCommentCell::setup(
    const std::shared_ptr<MangaDetailsCommentViewModel> &vm) {
  disposeBag.clear();
  MvvmCollectionViewCell::setup(vm);
  const auto &m = vm->model;
  nameLabel->setText(m.user);
  dateLabel->setText(displayDate(m.date));
  textLabel->setAttributedText(
      htmlToAttributedString(m.html.empty() ? m.text : m.html));
  disposeBag.push_back(vm->state.bind(
      [weak = weak_from_base<MangaDetailsCommentCell>()](const auto &) {
        if (auto self = weak.lock())
          self->applyVote();
      }));
  pinImageView->setHidden(!m.isPinned);
  messageContainer->layer()->setBorderWidth(m.isPinned || m.score >= 10 ? 1
                                                                        : 0);
  messageContainer->layer()->setBorderColor(
      m.isPinned ? tintColor()
                 : UIColor(205 / 255.f, 127 / 255.f, 50 / 255.f, 1));
  for (auto v : hierarchyLines)
    v->removeFromSuperview();
  hierarchyLines.clear();
  for (int i = 0; i < m.hierarchy; ++i) {
    auto v = new_shared<UIView>();
    v->setBackgroundColor(UIColor::gray);
    contentView()->addSubview(v);
    hierarchyLines.push_back(v);
  }
  auto weak = weak_from_base<MangaDetailsCommentCell>();
  disposeBag.push_back(vm->isExpanded.bind([weak](bool e) {
    if (auto self = weak.lock())
      self->applyReplies(e);
  }));
  disposeBag.push_back(vm->repliesLoading.bind([weak](bool l) {
    if (auto self = weak.lock()) {
      if (l)
        self->repliesActivityView->startAnimating();
      else
        self->repliesActivityView->stopAnimating();
      auto config = *self->repliesButton->configuration();
      if (l)
        config.setTitleTextAttributesTransformer([](auto attributes) {
          attributes.foregroundColor = UIColor::clear;
          return attributes;
        });
      else
        config.setTitleTextAttributesTransformer({});
      self->repliesButton->setConfiguration(config);
    }
  }));
  if (!superview().expired())
    loadAvatar();
}

void MangaDetailsCommentCell::didMoveToSuperview() {
  MvvmCollectionViewCell::didMoveToSuperview();
  if (!superview().expired() && viewModel) {
    loadAvatar();
  } else {
    ++generation;
    activityView->stopAnimating();
  }
}

void MangaDetailsCommentCell::loadAvatar() {
  // Collection fitting configures detached cells for the same models. Only
  // mounted rows need avatar decoding, requests, or an activity indicator.
  const auto ticket = ++generation;
  static const auto placeholder = UIImage::fromRes("icons/NoUserAvatar.png");
  imageView->setImage(placeholder);
  if (!viewModel->model.image.empty()) {
    activityView->startAnimating();
    auto weak = weak_from_base<MangaDetailsCommentCell>();
    viewModel->services->image(viewModel->model.image, [weak, ticket](auto r) {
      if (auto self = weak.lock(); self && self->generation == ticket) {
        self->activityView->stopAnimating();
        if (r)
          self->imageView->setImage(r.value);
      }
    });
  } else
    activityView->stopAnimating();
}
void MangaDetailsCommentCell::applyReplies(bool expanded) {
  auto c = expanded ? UIButtonConfiguration::filledButtonConfiguration()
                    : UIButtonConfiguration::tintedButtonConfiguration();
  c.setButtonSize(UIButtonConfigurationSize::mini);
  c.setTitle("Ответы (" + std::to_string(viewModel->model.childrenCount) + ")");
  repliesButton->setConfiguration(c);
  repliesButton->setHidden(viewModel->model.childrenCount == 0);
  setNeedsLayout();
}
void MangaDetailsCommentCell::prepareForReuse() {
  ++generation;
  MvvmCollectionViewCell::prepareForReuse();
}
NXFloat MangaDetailsCommentCell::messageHeight(NXFloat width) {
  auto name = nameLabel->sizeThatFits({width, 10000});
  auto date = dateLabel->sizeThatFits({width, 10000});
  return 16 + std::max(name.height, date.height) + 8 +
         textLabel->sizeThatFits({std::max(0.f, width - 16), 10000}).height;
}
NXFloat MangaDetailsCommentCell::actionsHeight() {
  NXFloat h = 0;
  for (auto b : {likeButton, dislikeButton, repliesButton, replyButton})
    if (!b->isHidden())
      h = std::max(h, b->sizeThatFits({1000, 1000}).height);
  return h;
}
NXSize MangaDetailsCommentCell::sizeThatFits(NXSize s) {
  const auto m = contentView()->layoutMargins();
  const auto width =
      std::max(0.f, s.width - m.left - m.right - hierarchyLines.size() * 8 -
                        (hierarchyLines.empty() ? 0 : 4) - 52);
  return {s.width,
          24 + std::max(36.f, messageHeight(width) + 8 + actionsHeight())};
}
void MangaDetailsCommentCell::layoutSubviews() {
  MvvmCollectionViewCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  NXFloat leading = m.left;
  for (auto v : hierarchyLines) {
    v->setFrame({leading, 0, 2, b.height()});
    leading += 8;
  }
  if (!hierarchyLines.empty())
    leading += 4;
  const auto x = leading + 52, width = std::max(0.f, b.width() - x - m.right);
  imageView->setFrame({leading, 8, 36, 36});
  activityView->setFrame({leading + 8, 16, 20, 20});
  pinImageView->setFrame({leading + 23, 4, 18, 17});
  const auto height = messageHeight(width);
  messageContainer->setFrame({x, 8, width, height});
  const auto date = dateLabel->sizeThatFits({width, 1000});
  const auto name =
      nameLabel->sizeThatFits({std::max(0.f, width - date.width - 16), 1000});
  const auto first = std::max(date.height, name.height);
  nameLabel->setFrame({8, 8, std::max(0.f, width - date.width - 16), first});
  dateLabel->setFrame(
      {std::max(8.f, width - date.width - 8), 8, date.width, first});
  textLabel->setFrame({8, 16 + first, std::max(0.f, width - 16),
                       std::max(0.f, height - 24 - first)});
  const auto ah = actionsHeight(), y = 16 + height;
  NXFloat ax = x;
  for (auto v : std::vector<std::shared_ptr<UIView>>{likeButton, scoreLabel,
                                                     dislikeButton}) {
    auto s = v->sizeThatFits({1000, 1000});
    v->setFrame({ax, y, s.width, ah});
    ax += s.width + 8;
  }
  const auto reply = replyButton->sizeThatFits({1000, 1000}),
             replies = repliesButton->sizeThatFits({1000, 1000});
  repliesButton->setFrame({x + width - replies.width, y, replies.width, ah});
  replyButton->setFrame({repliesButton->isHidden()
                             ? x + width - reply.width
                             : x + width - replies.width - 8 - reply.width,
                         y, reply.width, ah});
  repliesActivityView->setFrame(
      {x + width - (replies.width + 20) / 2, y + (ah - 20) / 2, 20, 20});
}
} // namespace ReManga
