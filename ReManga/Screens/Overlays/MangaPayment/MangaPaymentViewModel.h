#pragma once
#include "Base/BaseViewModel.h"
#include "services/Services.hpp"
namespace ReManga {
class MangaPaymentViewModel : public BaseViewModel {
public:
  MangaPaymentViewModel(Chapter chapter, std::shared_ptr<Services> services,
                        std::function<void()> purchased)
      : model(std::move(chapter)), services(std::move(services)),
        purchased(std::move(purchased)) {}
  Chapter model;
  std::string cost() const {
    const auto &account = services->account.value();
    return "Стоимость " + model.price.value_or("") +
           (account && account->currency ? "\nНа вашем счету " + *account->currency : "");
  }
  void pay() {
    if (state.value().kind == ViewModelState::Kind::loading || model.isAvailable)
      return;
    state.accept({ViewModelState::Kind::loading});
    auto weak = std::weak_ptr<MangaPaymentViewModel>(
        std::static_pointer_cast<MangaPaymentViewModel>(shared_from_this()));
    services->buyChapter(model.id, [weak, purchased = purchased](auto result) {
      if (result && result.value) {
        if (auto self = weak.lock())
          self->model.isAvailable = true;
        purchased();
      } else if (auto self = weak.lock()) {
        self->state.accept({ViewModelState::Kind::error, result.error, [weak] {
          if (auto payment = weak.lock())
            payment->state.accept({});
        }});
      }
    });
  }

private:
  std::shared_ptr<Services> services;
  std::function<void()> purchased;
};
} // namespace ReManga
