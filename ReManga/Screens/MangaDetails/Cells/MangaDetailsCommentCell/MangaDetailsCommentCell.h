#pragma once
#include "Classes/Impls/MvvmCollectionViewCell.h"
#include "MangaDetailsCommentViewModel.h"
namespace ReManga {
class MangaDetailsCommentCell
    : public MvvmCollectionViewCell<MangaDetailsCommentViewModel> {
public:
  MangaDetailsCommentCell();
  void setup(const std::shared_ptr<MangaDetailsCommentViewModel> &) override;
  void didMoveToSuperview() override;
  void prepareForReuse() override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;
  void layoutSubviews() override;

private:
  std::shared_ptr<NXKit::UIView> messageContainer;
  std::shared_ptr<NXKit::UILabel> nameLabel, dateLabel, textLabel, scoreLabel;
  std::shared_ptr<NXKit::UIImageView> imageView, pinImageView;
  std::shared_ptr<NXKit::UIActivityIndicatorView> activityView,
      repliesActivityView;
  std::shared_ptr<NXKit::UIButton> likeButton, dislikeButton, repliesButton,
      replyButton;
  std::vector<std::shared_ptr<NXKit::UIView>> hierarchyLines;
  size_t generation = 0;
  void loadAvatar();
  void applyVote();
  void applyReplies(bool);
  NXKit::NXFloat messageHeight(NXKit::NXFloat);
  NXKit::NXFloat actionsHeight();
};
} // namespace ReManga
