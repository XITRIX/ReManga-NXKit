#include "Http.hpp"
#include <curl/curl.h>
#include <new>
#include <stdexcept>
namespace ReManga {
namespace {
size_t receive(char *ptr, size_t size, size_t count, void *context) {
  auto &bytes = *static_cast<std::vector<std::byte> *>(context);
  const auto n = size * count;
  if (n > 32 * 1024 * 1024 || bytes.size() > 32 * 1024 * 1024 - n)
    return 0;
  const auto *start = reinterpret_cast<std::byte *>(ptr);
  bytes.insert(bytes.end(), start, start + n);
  return n;
}
} // namespace
HTTPResponse requestHTTPS(const HTTPRequest &request) {
  static const auto initialized = curl_global_init(CURL_GLOBAL_DEFAULT);
  if (initialized != CURLE_OK)
    throw std::runtime_error("Ошибка сети");
  auto *h = curl_easy_init();
  if (!h)
    throw std::runtime_error("Ошибка сети");
  struct Cleanup {
    CURL *h;
    curl_slist *headers = nullptr;
    ~Cleanup() { curl_slist_free_all(headers); curl_easy_cleanup(h); }
    void addHeader(const std::string &header) {
      auto *next = curl_slist_append(headers, header.c_str());
      if (!next)
        throw std::bad_alloc();
      headers = next;
    }
  } cleanup{h};
  HTTPResponse response;
  curl_easy_setopt(h, CURLOPT_URL, request.url.c_str());
  curl_easy_setopt(h, CURLOPT_FOLLOWLOCATION, request.allowsRedirects() ? 1L : 0L);
  if (request.method != HTTPMethod::get) {
    curl_easy_setopt(h, CURLOPT_CUSTOMREQUEST,
        request.method == HTTPMethod::post ? "POST" : "DELETE");
    curl_easy_setopt(h, CURLOPT_POSTFIELDS, request.body.data());
    curl_easy_setopt(h, CURLOPT_POSTFIELDSIZE_LARGE, static_cast<curl_off_t>(request.body.size()));
    cleanup.addHeader("Content-Type: application/json; charset=utf-8");
  }
  if (!request.authorization.empty())
    cleanup.addHeader("Authorization: " + request.authorization);
  if (cleanup.headers)
    curl_easy_setopt(h, CURLOPT_HTTPHEADER, cleanup.headers);
  curl_easy_setopt(h, CURLOPT_MAXREDIRS, 4L);
  curl_easy_setopt(h, CURLOPT_PROTOCOLS, CURLPROTO_HTTPS);
  curl_easy_setopt(h, CURLOPT_REDIR_PROTOCOLS, CURLPROTO_HTTPS);
#ifdef PLATFORM_SWITCH2
  curl_easy_setopt(h, CURLOPT_CAINFO, "romfs:/cacert.pem");
#endif
  curl_easy_setopt(h, CURLOPT_NOSIGNAL, 1L);
  curl_easy_setopt(h, CURLOPT_CONNECTTIMEOUT, 12L);
  curl_easy_setopt(h, CURLOPT_TIMEOUT, 40L);
  curl_easy_setopt(h, CURLOPT_ACCEPT_ENCODING, "");
  curl_easy_setopt(h, CURLOPT_USERAGENT, "ReManga-NXKit/0.1");
  curl_easy_setopt(h, CURLOPT_REFERER, "https://remanga.org/");
  curl_easy_setopt(h, CURLOPT_WRITEFUNCTION, receive);
  curl_easy_setopt(h, CURLOPT_WRITEDATA, &response.bytes);
  auto result = curl_easy_perform(h);
  if (result != CURLE_OK)
    throw HTTPTransportError(
        curl_easy_strerror(result),
        result == CURLE_SSL_CONNECT_ERROR || result == CURLE_RECV_ERROR ||
            result == CURLE_SEND_ERROR || result == CURLE_PARTIAL_FILE ||
            result == CURLE_GOT_NOTHING);
  curl_easy_getinfo(h, CURLINFO_RESPONSE_CODE, &response.status);
  return response;
}
} // namespace ReManga
