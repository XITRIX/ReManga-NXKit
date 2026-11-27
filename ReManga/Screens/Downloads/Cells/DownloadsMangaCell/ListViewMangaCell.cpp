#include "ListViewMangaCell.h"
using namespace NXKit;
namespace ReManga {
std::shared_ptr<UICollectionViewCell>
ListViewMangaViewModelProtocol::makeCell() const {
  return new_shared<ListViewMangaCell>(services);
}
void ListViewMangaViewModelProtocol::setupCell(
    const std::shared_ptr<UICollectionViewCell> &cell) {
  auto target = std::dynamic_pointer_cast<ListViewMangaCell>(cell);
  target->setup(std::dynamic_pointer_cast<ListViewMangaViewModelProtocol>(
      shared_from_this()));
}
ListViewMangaCell::ListViewMangaCell(std::shared_ptr<Services> s)
    : services(std::move(s)) {
  titleLabel = new_shared<UILabel>();
  titleLabel->setFont(UIFont::systemFontOfSize(17, UIFontWeightSemibold));
  titleLabel->setNumberOfLines(0);
  subtitleLabel = new_shared<UILabel>();
  subtitleLabel->setFont(UIFont::systemFontOfSize(15, UIFontWeightSemibold));
  subtitleLabel->setTextColor(UIColor::secondaryLabel);
  imageView = new_shared<UIImageView>();
  imageView->setContentMode(UIViewContentMode::scaleAspectFill);
  imageView->setClipsToBounds(true);
  imageView->layer()->setCornerRadius(8);
  imageView->layer()->setCornerCurve(CALayerCornerCurve::continuous);
  backendLogoHolder = new_shared<UIBlurView>();
  backendLogoHolder->layer()->setCornerRadius(4);
  backendLogoHolder->layer()->setCornerCurve(CALayerCornerCurve::continuous);
  backendLogoHolder->setClipsToBounds(true);
  backendLogo = new_shared<UIImageView>();
  backendLogo->setContentMode(UIViewContentMode::scaleAspectFit);
  backendLogo->setTintColor(UIColor::label);
  backendLogoHolder->addSubview(backendLogo);
  auto c = UIButtonConfiguration::filledButtonConfiguration();
  c.setCornerStyle(UIButtonConfigurationCornerStyle::capsule);
  c.setButtonSize(UIButtonConfigurationSize::large);
  c.setImage(UIImage::systemImageNamed("play.fill"));
  continueReadingButton = UIButton::buttonWithConfiguration(
      c, UIAction("", [weak = weak_from_base<ListViewMangaCell>()] {
        if (auto self = weak.lock(); self && self->viewModel)
          self->viewModel->continueReading();
      }));
  continueReadingButtonLoader = new_shared<UIActivityIndicatorView>();
  continueReadingButtonLoader->setColor(UIColor::white);
  for (auto child : std::vector<std::shared_ptr<UIView>>{
           imageView, backendLogoHolder, titleLabel, subtitleLabel,
           continueReadingButton, continueReadingButtonLoader})
    contentView()->addSubview(child);
}
void ListViewMangaCell::setup(
    const std::shared_ptr<ListViewMangaViewModelProtocol> &vm) {
  disposeBag.clear();
  MvvmCollectionViewListCell::setup(vm);
  auto weak = weak_from_base<ListViewMangaCell>();
  disposeBag.push_back(vm->title.bind([weak](const auto &v) {
    if (auto self = weak.lock())
      self->titleLabel->setText(v);
  }));
  disposeBag.push_back(vm->subtitle.bind([weak](const auto &v) {
    if (auto self = weak.lock())
      self->subtitleLabel->setText(v.value_or(""));
  }));
  disposeBag.push_back(vm->backendImage.bind([weak](const auto &v) {
    if (auto self = weak.lock()) {
      self->backendLogo->setImage(v);
      self->backendLogoHolder->setHidden(!v);
    }
  }));
  disposeBag.push_back(vm->hasContinueButton.bind([weak](bool v) {
    if (auto self = weak.lock()) {
      self->continueReadingButton->setHidden(!v);
      self->setAccessories(
          v ? std::vector<UICellAccessory>{}
            : std::vector{UICellAccessory::disclosureIndicator()});
    }
  }));
  disposeBag.push_back(vm->continueButtonLoading.bind([weak](bool v) {
    if (auto self = weak.lock()) {
      if (v)
        self->continueReadingButtonLoader->startAnimating();
      else
        self->continueReadingButtonLoader->stopAnimating();
      auto c = self->continueReadingButton->configuration().value();
      c.setImage(v ? nullptr : UIImage::systemImageNamed("play.fill"));
      self->continueReadingButton->setConfiguration(c);
    }
  }));
  disposeBag.push_back(vm->image.bind([weak](const auto &url) {
    if (auto self = weak.lock()) {
      const auto generation = ++self->imageGeneration;
      self->imageView->setImage(nullptr);
      if (url)
        self->services->image(*url, [weak, generation](auto result) {
          if (auto self = weak.lock();
              self && self->imageGeneration == generation && result)
            self->imageView->setImage(result.value);
        });
    }
  }));
  setNeedsLayout();
}
void ListViewMangaCell::prepareForReuse() {
  MvvmCollectionViewListCell::prepareForReuse();
  ++imageGeneration;
  imageView->setImage(nullptr);
  continueReadingButtonLoader->stopAnimating();
}
NXSize ListViewMangaCell::sizeThatFits(NXSize size) {
  const auto m = contentView()->layoutMargins();
  // The UIKit list cell lays out its accessory container before self-sizing.
  // Measure the same content viewport used below instead of guessing the
  // disclosure accessory's width in application code.
  const auto accessoryWidth =
      std::max(0.f, bounds().width() - contentView()->bounds().width());
  const auto contentWidth = std::max(0.f, size.width - accessoryWidth);
  const auto textWidth = std::max(
      0.f,
      contentWidth - m.left - m.right - 76 / 1.41f - 16 -
          (viewModel && viewModel->hasContinueButton.value() ? 66.f : 0.f));
  const auto textHeight =
      titleLabel->sizeThatFits({textWidth, 10000}).height + 8 +
      subtitleLabel->sizeThatFits({textWidth, 10000}).height;
  return {size.width, 16 + std::max(76.f, textHeight)};
}
void ListViewMangaCell::layoutSubviews() {
  MvvmCollectionViewListCell::layoutSubviews();
  const auto b = contentView()->bounds();
  const auto m = contentView()->layoutMargins();
  const auto coverWidth = 76 / 1.41f;
  const auto coverY = (b.height() - 76) / 2;
  imageView->setFrame({m.left, coverY, coverWidth, 76});
  backendLogoHolder->setFrame({m.left + coverWidth - 14, coverY + 4, 22, 22});
  backendLogo->setFrame({2, 2, 18, 18});
  const auto buttonWidth = continueReadingButton->isHidden() ? 0.f : 66.f;
  const auto x = m.left + coverWidth + 16;
  const auto width = std::max(0.f, b.width() - m.right - buttonWidth - x);
  const auto a = titleLabel->sizeThatFits({width, 10000}).height,
             c = subtitleLabel->sizeThatFits({width, 10000}).height;
  const auto y = (b.height() - a - 8 - c) / 2;
  titleLabel->setFrame({x, y, width, a});
  subtitleLabel->setFrame({x, y + a + 8, width, c});
  continueReadingButton->setFrame(
      {b.width() - m.right - 50, (b.height() - 50) / 2, 50, 50});
  continueReadingButtonLoader->setFrame(
      {b.width() - m.right - 35, (b.height() - 20) / 2, 20, 20});
}
} // namespace ReManga
