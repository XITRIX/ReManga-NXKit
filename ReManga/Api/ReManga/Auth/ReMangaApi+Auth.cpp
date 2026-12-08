#include "Api/ReManga/ReMangaApi.h"
using namespace NXKit;

namespace ReManga {
namespace {
void showLoginError(UIViewController &from, std::string error) {
  auto alert = UIAlertController::alertControllerWithTitle("Ошибка", std::move(error));
  alert->addAction(std::make_shared<UIAlertAction>("ОК", UIAlertActionStyle::cancel));
  from.present(alert, true);
}

void showEmailAlert(const std::shared_ptr<UIViewController> &from,
                    const std::shared_ptr<Services> &services) {
  auto alert = UIAlertController::alertControllerWithTitle("Авторизация", "");
  alert->addTextField([](const auto &field) {
    field->setPlaceholder("Почта");
    field->setTextContentType(UITextContentType::username);
    field->setKeyboardType(UIKeyboardType::emailAddress);
  });
  alert->addTextField([](const auto &field) {
    field->setPlaceholder("Пароль");
    field->setTextContentType(UITextContentType::password);
    field->setSecureTextEntry(true);
  });
  alert->addAction(std::make_shared<UIAlertAction>("Закрыть", UIAlertActionStyle::cancel));
  // Retain the fields until the action runs after dismissal. They do not
  // retain the alert, and the password is cleared immediately on submission.
  auto submit = std::make_shared<UIAlertAction>("Продолжить", UIAlertActionStyle::defaultStyle,
      [weak = std::weak_ptr<UIViewController>(from), services, fields = alert->textFields()](auto) {
        auto email = fields[0]->text();
        auto password = fields[1]->text();
        fields[1]->setText({});
        services->signIn(std::move(email), std::move(password), [weak](auto result) {
          if (auto owner = weak.lock(); owner && !result && owner->view()->window())
            showLoginError(*owner, std::move(result.error));
        });
      });
  alert->addAction(submit);
  from->present(alert, true);
}
}

void ReMangaApi::showAuthScreen(const std::shared_ptr<UIViewController> &from) {
  auto alert = UIAlertController::alertControllerWithTitle("Войти в аккаунт", "");
  alert->addAction(std::make_shared<UIAlertAction>("Почта", UIAlertActionStyle::defaultStyle,
      [weak = std::weak_ptr<UIViewController>(from), services = services](auto) {
        if (auto owner = weak.lock())
          showEmailAlert(owner, services);
      }));
  alert->addAction(std::make_shared<UIAlertAction>("Закрыть", UIAlertActionStyle::cancel));
  from->present(alert, true);
}
} // namespace ReManga
