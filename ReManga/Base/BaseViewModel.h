#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include <string>
namespace ReManga {
struct ViewModelState {
  enum class Kind { normal, loading, error };
  Kind kind = Kind::normal;
  std::string error;
  std::function<void()> task;
  enum class ErrorCode { generic, needPayment, unauthorized };
  ErrorCode code = ErrorCode::generic;
};
class BaseViewModel : public MvvmViewModel {
public:
  virtual ~BaseViewModel() = default;
  BehaviorRelay<ViewModelState> state{ViewModelState{}};
};
} // namespace ReManga
