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
enum class HTTPMethod { get, post, delete_ };
struct HTTPRequest {
  std::string url;
  HTTPMethod method = HTTPMethod::get;
  std::string body;
  std::string authorization;
  bool allowsRedirects() const {
    return method == HTTPMethod::get && authorization.empty();
  }
};
class HTTPTransportError : public std::runtime_error {
public:
  HTTPTransportError(std::string message, bool retryable)
      : std::runtime_error(std::move(message)), retryable(retryable) {}
  bool retryable;
};
HTTPResponse requestWithRetry(const std::function<HTTPResponse()> &request);
HTTPResponse requestHTTPS(const HTTPRequest &);
} // namespace ReManga
