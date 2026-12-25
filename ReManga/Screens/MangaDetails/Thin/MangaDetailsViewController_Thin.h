#pragma once
#include "Base/BaseViewController.h"
#include "Classes/Utils/CollectionViewUtils/MvvmCollectionViewLayout.h"
#include "Screens/MangaDetails/MangaDetailsViewModel.h"
#include "Utils/Views/GradientView.h"
#include "Utils/Views/UIFluidGradientView.h"
namespace ReManga {
class MangaDetailsViewController
    : public BaseViewController<MangaDetailsViewModel> {
public:
  explicit MangaDetailsViewController(std::shared_ptr<MangaDetailsViewModel>);
  void viewDidLoad() override;
  void viewDidLayoutSubviews() override;
  void viewWillAppear(bool) override;
  std::shared_ptr<NXKit::UICollectionView> collectionView;
  void updateCollectionViewInset();
  void updateBackgroundImageSize();

private:
  class Delegates;
  class BackgroundView;
  std::shared_ptr<Delegates> delegates;
  std::shared_ptr<MvvmCollectionViewDataSource> dataSource;
  std::shared_ptr<BackgroundView> imageViewHolder;
  std::shared_ptr<NXKit::UIImageView> imageView;
  std::shared_ptr<NXKit::UILabel> titleLabel, subtitleLabel, navTitleLabel;
  std::shared_ptr<NXKit::UIView> headerCapView, fluidGradientViewHolder;
  std::shared_ptr<GradientView> gradientView;
  std::shared_ptr<UIFluidGradientView> fluidGradientView;
  std::shared_ptr<NXKit::GlassContainerView> actionContainer;
  std::shared_ptr<NXKit::UIButton> bookmarkButton, continueButton;
  std::shared_ptr<NXKit::UIActivityIndicatorView> activityIndicator,
      continueButtonLoadingIndicator;
  NXKit::NXFloat contentOffset() const;
  size_t imageGeneration = 0;
  void layoutBackground();
  void applyBookmarksMenu();
  void updateGradientBlobsView(const std::optional<UIImageColors> &);
};
} // namespace ReManga
