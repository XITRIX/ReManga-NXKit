#pragma once
#include "Base/BaseViewController.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewDataSource.h"
#include "MangaReaderViewModel.h"
#include <UIPinchGestureRecognizer.h>
#include <UICollectionViewFlowLayout.h>
#include <UIToolbar.h>
namespace ReManga {
class MangaReaderHeaderView : public NXKit::UIView {
public:
  MangaReaderHeaderView();
  std::shared_ptr<NXKit::UIButton> previousButton, nextButton,
      headerTitleButton;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;
  void layoutSubviews() override;

private:
  std::shared_ptr<NXKit::UIView> navBarViewBackground;
};
class MangaReaderViewController
    : public BaseViewController<MangaReaderViewModel> {
public:
  explicit MangaReaderViewController(std::shared_ptr<MangaReaderViewModel>);
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;
  void stateDidChange(const ViewModelState &) override;
  void attachOverlayViewController(
      const std::shared_ptr<NXKit::UIViewController> &) override;
  std::shared_ptr<NXKit::UICollectionView> collectionView;
  void setBarsHidden(bool);
  bool isBarsHidden() const { return barsHidden; }
  void toggleBarsHidden();

private:
  class Delegates;
  std::shared_ptr<NXKit::UICollectionViewFlowLayout> pageLayout;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<MvvmCollectionViewDataSource> dataSource;
  std::shared_ptr<NXKit::UINavigationBar> navigationBar;
  std::shared_ptr<NXKit::UIToolbar> toolBar;
  std::shared_ptr<MangaReaderHeaderView> navHeaderView;
  std::shared_ptr<NXKit::UIButton> likeButton, commentsButton, bookmarkButton;
  std::shared_ptr<NXKit::UIBarButtonItem> likeButtonItem, bookmarkButtonItem;
  std::shared_ptr<NXKit::UIPinchGestureRecognizer> pinchGesture;
  std::optional<NXKit::NXPoint> zoomStartLocation;
  bool barsHidden = false;
  size_t lastPage = SIZE_MAX;
  void applyModels(const std::vector<std::shared_ptr<MvvmViewModel>> &);
  void applyMenu();
  void applyBookmarksMenu();
  void zoomReader();
  void resetZoom(bool);
  bool couldHideNavigation() const;
  void setNavigationVisibility(const std::shared_ptr<NXKit::UIScrollView> &);
};
} // namespace ReManga
