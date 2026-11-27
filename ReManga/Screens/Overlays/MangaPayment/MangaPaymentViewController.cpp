#include "MangaPaymentViewController.h"
using namespace NXKit;
namespace ReManga {
void MangaPaymentViewController::viewDidLoad() {
  titleLabel = new_shared<UILabel>();
  titleLabel->setText("Эта глава платная");
  titleLabel->setFont(UIFont::boldSystemFontOfSize(22));
  titleLabel->setTextAlignment(NSTextAlignment::center);
  costLabel = new_shared<UILabel>();
  costLabel->setText(viewModel->cost());
  costLabel->setFont(UIFont::systemFontOfSize(15));
  costLabel->setTextAlignment(NSTextAlignment::center);
  costLabel->setNumberOfLines(0);
  auto config = UIButtonConfiguration::filledButtonConfiguration();
  config.setCornerStyle(UIButtonConfigurationCornerStyle::large);
  config.setTitle("Хочу прочитать");
  config.setTitleTextAttributesTransformer([](auto a) {
    a.fontSize = 17;
    a.fontWeight = 600;
    return a;
  });
  payButton = UIButton::buttonWithConfiguration(
      config,
      UIAction("", [weak = weak_from_base<MangaPaymentViewController>()] {
        if (auto self = weak.lock()) {
          auto alert = UIAlertController::alertControllerWithTitle(
              "Подтверждение оплаты",
              "С вашего счёта будет списано " +
                  self->viewModel->model.price.value_or(""));
          alert->addAction(std::make_shared<UIAlertAction>(
              "Закрыть", UIAlertActionStyle::cancel));
          auto pay = std::make_shared<UIAlertAction>(
              "Оплатить", UIAlertActionStyle::destructive, [weak](auto) {
                if (auto self = weak.lock())
                  self->viewModel->pay();
              });
          alert->addAction(pay);
          alert->setPreferredAction(pay);
          self->present(alert, true);
        }
      }));
  for (auto v :
       std::vector<std::shared_ptr<UIView>>{titleLabel, costLabel, payButton})
    view()->addSubview(v);
  BaseViewController::viewDidLoad();
}
void MangaPaymentViewController::viewDidLayoutSubviews() {
  const auto b = view()->bounds();
  const auto safe = view()->safeAreaInsets();
  const auto left = safe.left + 42,
             width = std::max(0.f, b.width() - safe.left - safe.right - 84);
  const auto title = titleLabel->sizeThatFits({width, 10000}),
             cost = costLabel->sizeThatFits({width, 10000});
  const auto height = title.height + 8 + cost.height + 24 + 48;
  const auto y = (b.height() - height) / 2;
  titleLabel->setFrame({left, y, width, title.height});
  costLabel->setFrame({left, y + title.height + 8, width, cost.height});
  payButton->setFrame({left, y + height - 48, width, 48});
  BaseViewController::viewDidLayoutSubviews();
}
} // namespace ReManga
