#pragma once
#include "Base/BaseViewModel.h"
#include "model/Models.hpp"
namespace ReManga {
class MangaPaymentViewModel : public BaseViewModel {
public:
  explicit MangaPaymentViewModel(Chapter chapter) : model(std::move(chapter)) {}
  Chapter model;
  std::string cost() const {
    return "Стоимость " + model.price.value_or("") + "\nНа вашем счету ";
  }
  void pay() {
    state.accept({ViewModelState::Kind::error,
                  "Требуется авторизация",
                  {},
                  ViewModelState::ErrorCode::unauthorized});
  }
};
} // namespace ReManga
