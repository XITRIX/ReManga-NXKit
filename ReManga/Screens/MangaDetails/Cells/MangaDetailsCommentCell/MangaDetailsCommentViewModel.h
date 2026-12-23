#pragma once
#include "Base/BaseViewModel.h"
#include "services/Services.hpp"
namespace ReManga {
class MangaDetailsCommentViewModel : public BaseViewModel {
public:
  Comment model;
  std::shared_ptr<Services> services;
  BehaviorRelay<bool> isExpanded{false}, repliesLoading{false};
  std::vector<std::shared_ptr<MangaDetailsCommentViewModel>> children;
  std::function<void()> expandedChanged;
  MangaDetailsCommentViewModel(Comment c, std::shared_ptr<Services> s)
      : model(std::move(c)), services(std::move(s)) {}
  void vote(bool like);
  void toggleReplies();
  void loadReplies(int page);
  std::vector<std::shared_ptr<MangaDetailsCommentViewModel>>
  allExpandedChildren();
  std::string reusableId() const override { return "MangaDetailsCommentCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
