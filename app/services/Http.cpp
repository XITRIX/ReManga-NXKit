#include "Http.hpp"
namespace ReManga {
HTTPResponse requestWithRetry(const std::function<HTTPResponse()> &request) {
  for (int attempt = 0;; ++attempt) {
    try {
      return request();
    } catch (const HTTPTransportError &error) {
      if (!error.retryable || attempt >= 2)
        throw;
    }
  }
}
} // namespace ReManga
