#include "ErrorViewController.h"
using namespace NXKit;
namespace ReManga {
void ErrorViewController::viewDidLoad() {
  UIViewController::viewDidLoad();
  view()->setBackgroundColor(UIColor::systemBackground);
  errorTitle = new_shared<UILabel>();
  errorTitle->setText("Error:");
  errorTitle->setFont(UIFont::systemFontOfSize(17, UIFontWeightSemibold));
  errorTitle->setTextAlignment(NSTextAlignment::center);
  errorText = new_shared<UILabel>();
  errorText->setFont(UIFont::systemFontOfSize(15));
  errorText->setTextAlignment(NSTextAlignment::center);
  errorText->setNumberOfLines(0);
  auto configuration = UIButtonConfiguration::filledButtonConfiguration();
  configuration.setTitle("Повторить");
  configuration.setCornerStyle(UIButtonConfigurationCornerStyle::large);
  retryButton = UIButton::buttonWithConfiguration(
      configuration,
      UIAction("", [weak = std::weak_ptr<ErrorViewModel>(viewModel)] {
        if (auto vm = weak.lock())
          if (vm->task.value())
            vm->task.value()();
      }));
  view()->addSubview(errorTitle);
  view()->addSubview(errorText);
  view()->addSubview(retryButton);
  disposeBag.push_back(viewModel->error.bind(
      [weak = weak_from_base<ErrorViewController>()](const auto &value) {
        if (auto self = weak.lock()) {
          self->errorText->setText(value);
          self->view()->setNeedsLayout();
        }
      }));
  disposeBag.push_back(viewModel->task.bind(
      [weak = weak_from_base<ErrorViewController>()](const auto &value) {
        if (auto self = weak.lock()) {
          self->retryButton->setHidden(!value);
          self->view()->setNeedsLayout();
        }
      }));
}
void ErrorViewController::viewDidLayoutSubviews() {
  UIViewController::viewDidLayoutSubviews();
  const auto b = view()->bounds();
  const auto safe = view()->safeAreaInsets();
  const auto width = std::max(0.f, b.width() - safe.left - safe.right - 84);
  const auto x = safe.left + 42;
  const auto a = errorTitle->sizeThatFits({width, 10000}).height;
  const auto c = errorText->sizeThatFits({width, 10000}).height;
  const auto total = a + 4 + c + (retryButton->isHidden() ? 0 : 60);
  const auto top = (b.height() - total) / 2;
  errorTitle->setFrame({x, top, width, a});
  errorText->setFrame({x, top + a + 4, width, c});
  retryButton->setFrame({x, top + a + 4 + c + 12, width, 48});
}
} // namespace ReManga
