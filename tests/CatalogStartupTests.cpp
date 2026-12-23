#include "Screens/Catalog/CatalogViewModel.h"
#include "services/AccountToken.hpp"
#include <DispatchQueue.h>
#include <atomic>
#include <chrono>
#include <iostream>

namespace NXKit {
class DispatchQueueTestHarness {
public:
  static void drain() { DispatchQueue::main()->performAll(); }
};
}

namespace ReManga {
// Link these instead of the platform Keychain implementation.
static std::string token;
std::string storedAccountToken() { return token; }
bool storeAccountToken(const std::string &value) {
  token = value;
  return true;
}
}

using namespace ReManga;
using namespace std::chrono_literals;
namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;

static void check(bool condition, const char *reason) {
  if (!condition)
    throw std::runtime_error(reason);
}

static void waitUntil(auto ready) {
  const auto deadline = Clock::now() + 5s;
  while (!ready()) {
    check(Clock::now() < deadline, "timed out waiting for Catalog");
    NXKit::DispatchQueueTestHarness::drain();
    std::this_thread::sleep_for(1ms);
  }
}

static HTTPResponse response(std::string_view text) {
  auto data = reinterpret_cast<const std::byte *>(text.data());
  return {200, {data, data + text.size()}};
}

enum class Order { catalogFirst, profileFirst, expired, guest };

static void run(Order order, const fs::path &root) {
  token = order == Order::guest ? "" : "fixture";
  std::atomic<int> authenticated{}, anonymous{}, profiles{}, badges{};
  std::atomic<bool> release{}, unexpected{};
  auto services = std::make_shared<Services>(root, [&](const HTTPRequest &request) {
    auto wait = [&] {
      const auto deadline = Clock::now() + 3s;
      while (!release && Clock::now() < deadline)
        std::this_thread::sleep_for(1ms);
      if (!release)
        unexpected = true;
    };
    if (request.url.find("search/catalog/") != std::string::npos && request.authorization.empty()) {
      ++anonymous;
      return response(R"({"results":[{"id":2}]})");
    }
    if (request.authorization != "bearer fixture" || request.allowsRedirects())
      unexpected = true;
    if (request.url.ends_with("users/current/")) {
      ++profiles;
      if (order != Order::profileFirst)
        wait();
      return response(R"({"id":7,"username":"test"})");
    }
    if (request.url.ends_with("users/7/user_bookmarks/")) {
      ++badges;
      return response(R"({"results":[{"id":3,"name":"Reading"}]})");
    }
    if (request.url.find("search/catalog/") != std::string::npos) {
      ++authenticated;
      if (order == Order::expired)
        return HTTPResponse{401, {}};
      if (order == Order::profileFirst)
        wait();
      return response(R"({"results":[{"id":1,"bookmark_type":3}]})");
    }
    unexpected = true;
    return HTTPResponse{404, {}};
  });
  auto vm = std::make_shared<CatalogViewModel>(services);
  int loads = 0;
  auto observer = vm->state.bind([&](const auto &state) {
    if (state.kind == ViewModelState::Kind::loading)
      ++loads;
  }, false);
  vm->binding();
  services->refreshAccount();
  auto hasRows = [&] { return !vm->items.value().empty(); };
  if (order == Order::profileFirst)
    waitUntil([&] { return services->account.value() && authenticated == 1; });
  else
    waitUntil(hasRows);
  auto first = hasRows() ? vm->items.value().front() : nullptr;
  release = true;
  if (order == Order::guest || order == Order::expired) {
    check(first->model.id == "2" && anonymous == 1 && token.empty(), "guest fallback");
    check(authenticated == (order == Order::expired ? 1 : 0), "initial authorization");
  } else {
    waitUntil([&] { return hasRows() && vm->items.value().front()->bookmark.value() == "Reading"; });
    check(!first || first == vm->items.value().front(), "row replaced on restore");
    check(loads == 1 && profiles == 1 && authenticated == 1 && anonymous == 0 &&
          badges == 1, "duplicate load or wrong authorization");
    services->signOut();
    waitUntil([&] { return hasRows() && vm->items.value().front()->model.id == "2"; });
    check(anonymous == 1, "sign-out should reload once");
  }
  check(!unexpected, "unexpected request, authorization or serialization");
}

int main() {
  NXKit::DispatchQueue::main();
  const auto root = fs::temp_directory_path() /
      ("remanga-catalog-" + std::to_string(Clock::now().time_since_epoch().count()));
  try {
    check(fs::create_directory(root), "test directory");
    for (auto order : {Order::catalogFirst, Order::profileFirst, Order::expired, Order::guest})
      run(order, root);
    fs::remove_all(root);
    std::cout << "Catalog startup tests passed\n";
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
