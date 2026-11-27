#pragma once
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
namespace ReManga {
struct HTTPResponse {
  long status = 0;
  std::vector<std::byte> bytes;
};
class HTTPTransportError : public std::runtime_error {
public:
  HTTPTransportError(std::string message, bool retryable)
      : std::runtime_error(std::move(message)), retryable(retryable) {}
  bool retryable;
};
HTTPResponse requestWithRetry(const std::function<HTTPResponse()> &request);
HTTPResponse requestHTTPS(const std::string &url);
} // namespace ReManga
