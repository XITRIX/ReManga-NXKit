#pragma once
#include "Base/BaseViewModel.h"
namespace ReManga {
class ErrorViewModel : public BaseViewModel {
public:
  explicit ErrorViewModel(const ViewModelState &state)
      : error(state.error), task(state.task) {}
  BehaviorRelay<std::string> error;
  BehaviorRelay<std::function<void()>> task;
};
} // namespace ReManga
