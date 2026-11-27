#pragma once
#include <functional>
#include <map>
#include <memory>
#include <vector>
namespace ReManga {
class Disposable {
public:
  explicit Disposable(std::function<void()> dispose)
      : _dispose(std::move(dispose)) {}
  ~Disposable() {
    if (_dispose)
      _dispose();
  }

private:
  std::function<void()> _dispose;
};
using DisposeBag = std::vector<std::shared_ptr<Disposable>>;
// Main-queue C++ translation of the reference's BehaviorRelay usage. This is
// application binding infrastructure; it does not replace a UIKit API.
template <class T> class BehaviorRelay {
  struct State {
    T value;
    size_t next = 0;
    std::map<size_t, std::function<void(const T &)>> observers;
  };

public:
  explicit BehaviorRelay(T value)
      : state(std::make_shared<State>(State{std::move(value)})) {}
  const T &value() const { return state->value; }
  void accept(T value) {
    state->value = value;
    const auto observers = state->observers;
    for (const auto &[id, callback] : observers)
      if (state->observers.contains(id))
        callback(value);
  }
  std::shared_ptr<Disposable> bind(std::function<void(const T &)> callback,
                                   bool initial = true) {
    const auto id = ++state->next;
    state->observers[id] = callback;
    auto disposable =
        std::make_shared<Disposable>([weak = std::weak_ptr<State>(state), id] {
          if (auto s = weak.lock())
            s->observers.erase(id);
        });
    if (initial)
      callback(state->value);
    return disposable;
  }

private:
  std::shared_ptr<State> state;
};
} // namespace ReManga
