#include "Services.hpp"
#include "ImageCache.hpp"
#include "Http.hpp"
#include "AccountToken.hpp"
#include <DispatchQueue.h>
#include <SDL3/SDL_log.h>
#include <algorithm>
#include <fstream>
#include <set>
#include <sstream>

namespace ReManga {
namespace fs = std::filesystem;
namespace {
const std::string api = "https://api.remanga.org/api/v2/";
const std::string commentsAPI = "https://api.remanga.org/api/v3/activity/comments/";
const std::string accountAPI = "https://api.remanga.org/api/users/";
std::string bearer(const std::string &token) {
  return token.empty() ? std::string{} : "bearer " + token;
}
class StatusError : public std::runtime_error {
public:
  explicit StatusError(long status)
      : std::runtime_error(status == 401 || status == 403
            ? "Требуется вход или доступ к этой главе ограничен"
            : "Сервер вернул HTTP " + std::to_string(status)), status(status) {}
  long status;
};
template <class F> void onMain(F task) {
  NXKit::DispatchQueue::main()->async(std::move(task));
}
void writeJSON(const fs::path &path, const Json &j) {
  const auto tmp = path.string() + ".tmp";
  {
    std::ofstream f(tmp, std::ios::trunc);
    f.exceptions(std::ios::badbit | std::ios::failbit);
    f << j.dump();
  }
  fs::rename(tmp, path);
}
Json readJSON(const fs::path &path, Json fallback = Json::object()) {
  std::ifstream f(path);
  if (!f)
    return fallback;
  auto j = Json::parse(f, nullptr, false);
  return j.is_discarded() ? fallback : j;
}
std::string key(const std::string &s) {
  uint64_t hash = 14695981039346656037ULL;
  for (unsigned char c : s) {
    hash ^= c;
    hash *= 1099511628211ULL;
  }
  std::ostringstream o;
  o << std::hex << hash;
  return o.str();
}

} // namespace
Services::Services(fs::path root, Transport transport, bool storesAccount)
    : _root(std::move(root)), _transport(std::move(transport)),
      _storesAccount(storesAccount),
      _state(readJSON(_root / "library.json")) {
  if (_storesAccount)
    _accessToken = storedAccountToken();
  if (!_state.is_object())
    _state = Json::object();
  fs::create_directories(_root / "cache");
  fs::create_directories(_root / "downloads");
  for (const char *field : {"history", "downloads"})
    if (!_state.contains(field) || !_state[field].is_array())
      _state[field] = Json::array();
  // Snapshot library state before workers start. Only cache consumers need
  // to wait for eviction, so catalog requests and the first frame can proceed.
  for (const auto &chapter : _state["downloads"])
    _launchDownloads.push_back(stringValue(chapter, "id"));
  _jobs.emplace_back([this] { prepareImageCache(); });
  for (int i = 0; i < 4; ++i)
    _workers.emplace_back([this] {
      for (;;) {
        std::function<void()> job;
        {
          std::unique_lock lock(_mutex);
          _ready.wait(lock, [this] { return _stopping || !_jobs.empty(); });
          if (_stopping)
            return;
          job = std::move(_jobs.front());
          _jobs.pop_front();
        }
        job();
      }
    });
}
Services::~Services() {
  {
    std::lock_guard lock(_mutex);
    _stopping = true;
    _jobs.clear();
  }
  _ready.notify_all();
  for (auto &worker : _workers)
    worker.join();
}
void Services::work(std::function<void()> job) {
  {
    std::lock_guard lock(_mutex);
    if (_stopping)
      return;
    _jobs.push_back(std::move(job));
  }
  _ready.notify_one();
}
std::vector<std::byte> Services::request(const std::string &url) {
  return request(HTTPRequest{url});
}
std::vector<std::byte> Services::request(const HTTPRequest &input) {
  if (!input.url.starts_with("https://") ||
      (!input.allowsRedirects() && !input.url.starts_with("https://api.remanga.org/")))
    throw std::runtime_error("Требуется защищённое соединение");
  auto response = input.method == HTTPMethod::get
      ? requestWithRetry([&] { return _transport(input); }) : _transport(input);
  if (response.status < 200 || response.status >= 300)
    throw StatusError(response.status);
  return std::move(response.bytes);
}
template <class T, class Parser>
void Services::apiGet(std::string url, Parser parse, Completion<T> done) {
  accountRequest<T>([this, url = std::move(url), parse](const auto &authorization) {
    return parse(requestJSON({url, HTTPMethod::get, {}, authorization}));
  }, std::move(done), false);
}
Json Services::requestJSON(const HTTPRequest &input) {
  auto bytes = request(input);
  if (bytes.empty())
    return Json::array();
  auto json = Json::parse(
      reinterpret_cast<const char *>(bytes.data()),
      reinterpret_cast<const char *>(bytes.data() + bytes.size()), nullptr, false);
  if (json.is_discarded())
    throw std::runtime_error("Некорректный ответ сервера");
  return json;
}
template <class T, class Work>
void Services::accountRequest(Work perform, Completion<T> done, bool requiresAccount) {
  const bool authenticated = !_accessToken.empty();
  if (!authenticated && requiresAccount) {
    done({{}, "Требуется авторизация"});
    return;
  }
  const auto generation = _accountGeneration;
  work([weak = weak_from_this(), generation,
        authorization = bearer(_accessToken),
        perform = std::move(perform), done = std::move(done)]() mutable {
    Result<T> result;
    bool expired = false;
    try {
      result.value = perform(authorization);
    } catch (const StatusError &error) {
      expired = !authorization.empty() && error.status == 401;
      result.error = error.what();
    } catch (const std::exception &error) {
      result.error = authorization.empty() ? error.what() : "Не удалось получить данные аккаунта";
    }
    onMain([weak, generation, expired, result = std::move(result), done = std::move(done)]() mutable {
      const auto self = weak.lock();
      if (!self)
        return;
      if (self->_accountGeneration != generation) {
        done({{}, "Сеанс изменился"});
        return;
      }
      if (expired)
        self->signOut();
      done(std::move(result));
    });
  });
}
void Services::signIn(std::string email, std::string password, Completion<bool> done) {
  if (email.empty() || password.empty()) {
    done({false, "Введите почту и пароль"});
    return;
  }
  const auto generation = ++_accountGeneration;
  _refreshingAccount = false;
  work([weak = weak_from_this(), this, generation, authorization = bearer(_accessToken),
        email = std::move(email),
        password = std::move(password), done = std::move(done)]() mutable {
    std::string token;
    Result<ApiMangaUserModel> result;
    try {
      const auto body = Json{{"user", email}, {"password", password},
                             {"g-recaptcha-response", "WITHOUT_TOKEN"}}.dump();
      token = parseEmailAccessToken(requestJSON({accountAPI + "login/", HTTPMethod::post, body, authorization}));
      result.value = parseAccount(requestJSON({api + "users/current/",
                                      HTTPMethod::get, {}, bearer(token)}));
    } catch (const StatusError &error) {
      result.error = error.status == 400 || error.status == 401 || error.status == 403
          ? "Неверный логин или пароль" : error.what();
    } catch (const std::exception &) {
      result.error = "Не удалось войти в аккаунт";
    }
    onMain([weak, generation, token = std::move(token), result = std::move(result),
            done = std::move(done)]() mutable {
      const auto self = weak.lock();
      if (!self || generation != self->_accountGeneration)
        return;
      if (!result) {
        done({false, std::move(result.error)});
        return;
      }
      if (self->_storesAccount && !storeAccountToken(token)) {
        done({false, "Не удалось сохранить сеанс"});
        return;
      }
      self->_accessToken = std::move(token);
      self->account.accept(std::move(result.value));
      done({true, {}});
    });
  });
}
bool Services::signOut() {
  const bool removed = !_storesAccount || storeAccountToken({});
  ++_accountGeneration;
  _refreshingAccount = false;
  const bool hadSession = !_accessToken.empty() || account.value().has_value();
  _accessToken.clear();
  // Expiry can precede the first profile response. Notify Catalog even then.
  if (hadSession)
    account.accept(std::nullopt);
  return removed;
}
void Services::refreshAccount() {
  if (_accessToken.empty() || _refreshingAccount)
    return;
  _refreshingAccount = true;
  accountRequest<ApiMangaUserModel>([this](const auto &authorization) {
    return parseAccount(requestJSON({api + "users/current/", HTTPMethod::get, {}, authorization}));
  }, [weak = weak_from_this(), generation = _accountGeneration](auto result) {
    if (const auto self = weak.lock(); self && generation == self->_accountGeneration) {
      self->_refreshingAccount = false;
      if (result && self->account.value() != result.value)
        self->account.accept(std::move(result.value));
    }
  });
}
std::vector<ApiMangaBookmarkModel> Services::bookmarkTypesFor(
    const std::string &userID, const std::string &authorization) {
  return parseBookmarkTypes(requestJSON({api + "users/" + encode(userID) +
      "/user_bookmarks/", HTTPMethod::get, {}, authorization}));
}
void Services::fetchBookmarkTypes(Completion<std::vector<ApiMangaBookmarkModel>> done) {
  if (!account.value()) {
    done({{}, "Требуется авторизация"});
    return;
  }
  accountRequest<std::vector<ApiMangaBookmarkModel>>(
      [this, userID = account.value()->id](const auto &authorization) {
        return bookmarkTypesFor(userID, authorization);
      }, std::move(done));
}
void Services::fetchBookmarks(Completion<BookmarkLibrary> done) {
  if (!account.value()) {
    done({{}, "Требуется авторизация"});
    return;
  }
  accountRequest<BookmarkLibrary>([this, userID = account.value()->id](const auto &authorization) {
    BookmarkLibrary library;
    try {
      library.types = bookmarkTypesFor(userID, authorization);
    } catch (const StatusError &error) {
      if (error.status == 401)
        throw;
    } catch (const std::exception &) {
      // The grid can still show bookmarks if their category names are unavailable.
    }
    const auto url = api + "users/" + encode(userID) + "/bookmarks/?ordering=-chapter_date&count=20&page=";
    std::set<std::string> seen;
    for (size_t page = 1;; ++page) {
      auto result = parseBookmarks(requestJSON({url + std::to_string(page),
                                       HTTPMethod::get, {}, authorization}));
      bool added = false;
      for (auto &item : result.items)
        if (seen.insert(item.id).second) {
          library.items.push_back(std::move(item));
          added = true;
        }
      if (!result.hasNext)
        return library;
      if (!added)
        throw std::runtime_error("Сервер повторил страницу закладок");
    }
  }, std::move(done));
}
void Services::setBookmark(std::string title, std::optional<std::string> type,
                           Completion<bool> done) {
  accountRequest<bool>([this, title = std::move(title), type = std::move(type)](const auto &authorization) {
    request({accountAPI + "bookmarks/", type ? HTTPMethod::post : HTTPMethod::delete_,
             bookmarkRequestBody(title, type).dump(), authorization});
    return true;
  }, std::move(done));
}
fs::path Services::cachePath(const std::string &url) const {
  return _root / "cache" / key(url);
}
fs::path Services::manifestPath(const std::string &id) const {
  return _root / "downloads" / (key(id) + ".json");
}
std::vector<std::byte> Services::cachedBytes(const std::string &url,
                                             const std::string &fallback) {
  prepareImageCache();
  const auto path = cachePath(url);
  // URL metadata prevents a hash collision from binding an unrelated image.
  auto meta = readJSON(path.string() + ".json");
  if (stringValue(meta, "url") == url) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (f) {
      const auto size = f.tellg();
      if (size > 0 && size <= 32 * 1024 * 1024) {
        std::vector<std::byte> bytes(static_cast<size_t>(size));
        f.seekg(0);
        f.read(reinterpret_cast<char *>(bytes.data()), size);
        if (f)
          return bytes;
      }
    }
  }
  std::vector<std::byte> bytes;
  try {
    bytes = request(url);
  } catch (const std::exception &) {
    if (fallback.empty() || fallback == url)
      throw;
    bytes = request(
        fallback); // Only the API's HTTPS alternate; TLS stays verified.
  }
  // One request per URL is coalesced by image(). Download jobs may race with
  // an image request, so each temporary file has a unique thread suffix.
  const auto tmp = path.string() + "." +
                   key(std::to_string(std::hash<std::thread::id>{}(
                       std::this_thread::get_id()))) +
                   ".tmp";
  {
    std::ofstream f(tmp, std::ios::binary);
    f.write(reinterpret_cast<const char *>(bytes.data()), bytes.size());
  }
  fs::rename(tmp, path);
  {
    std::lock_guard lock(_mutex);
    writeJSON(path.string() + ".json", {{"url", url}});
  }
  return bytes;
}
void Services::prepareImageCache() {
  std::call_once(_cacheMaintenance, [this] {
    try {
      trimImageCache(_root / "cache", 256 * 1024 * 1024, [this] {
        std::set<std::string> pinned;
        for (const auto &id : _launchDownloads)
          for (const auto &page : readJSON(manifestPath(id), Json::array()))
            pinned.insert(cachePath(stringValue(page, "url")).filename().string());
        return pinned;
      });
    } catch (const std::exception &error) {
      // A file can disappear during a user-initiated download removal.
      // Leave any remaining eviction for the next launch.
      SDL_Log("ReManga cache maintenance skipped: %s", error.what());
    }
    _launchDownloads.clear();
  });
}
void Services::catalog(int page, std::string query, std::string sort,
                       std::vector<Tag> filters, Completion<CatalogPage> done) {
  std::string url = api + (query.empty()
      ? "search/catalog/?count=30&ordering=-" + encode(sort)
      : "search/?count=30&field=titles&query=" + encode(query));
  url += "&page=" + std::to_string(page);
  for (const auto &filter : filters)
    url += "&" + encode(filter.kind) + "=" + encode(filter.id);
  apiGet(std::move(url), parseCatalog, std::move(done));
}
void Services::details(Manga manga, Completion<Manga> done) {
  apiGet(api + "titles/" + encode(manga.slug) + "/", [](const Json &json) {
    auto result = parseManga(json);
    if (json.contains("cover") && json["cover"].is_object())
      result.cover = resolveURL(stringValue(
          json["cover"], "high", stringValue(json["cover"], "mid")));
    return result;
  }, std::move(done));
}
void Services::chapters(std::string branch, int page,
                        Completion<ChapterList> done) {
  const auto url = api + "titles/chapters/?branch_id=" + encode(branch) +
                   "&ordering=-index&user_data=1&count=30&page=" + std::to_string(page);
  apiGet(url, parseChapters, std::move(done));
}
void Services::pages(std::string chapter, bool offline,
                     Completion<std::vector<Page>> done) {
  if (!offline) {
    const auto url = api + "titles/chapters/" + encode(chapter) + "/";
    apiGet(url, parsePages, std::move(done));
    return;
  }
  work([this, chapter = std::move(chapter), done = std::move(done)] {
    Result<std::vector<Page>> r;
    try {
      auto j = readJSON(manifestPath(chapter), Json::array());
      for (const auto &p : j)
        r.value.push_back({p.at("url"), p.at("width"), p.at("height")});
      if (r.value.empty())
        throw std::runtime_error("Глава не загружена");
    } catch (const std::exception &e) {
      r.error = e.what();
    }
    onMain([done, r = std::move(r)]() mutable { done(std::move(r)); });
  });
}
void Services::buyChapter(std::string id, Completion<bool> done) {
  if (!_activePurchases.insert(id).second) {
    done({false, "Покупка этой главы уже выполняется"});
    return;
  }
  accountRequest<bool>([this, id](const auto &authorization) {
    auto result = requestJSON({"https://api.remanga.org/api/billing/buy-chapter/",
                               HTTPMethod::post, chapterPurchaseBody(id).dump(), authorization});
    return stringValue(result, "msg") == "Ok";
  }, [this, id, done = std::move(done)](Result<bool> result) {
    _activePurchases.erase(id);
    if (result && result.value)
      refreshAccount();
    else if (result)
      result.error = "Сервер не подтвердил покупку главы";
    done(std::move(result));
  });
}
void Services::toggleChapterLike(std::string id, Completion<bool> done) {
  accountRequest<bool>([this, id = std::move(id)](const auto &authorization) {
    // ReManga toggles the same chapter vote for both like and unlike.
    request({api + "activity/vote/", HTTPMethod::post,
             chapterVoteBody(id).dump(), authorization});
    return true;
  }, std::move(done));
}
void Services::voteComment(std::string id, bool like, Completion<bool> done) {
  accountRequest<bool>([this, id = std::move(id), like](const auto &authorization) {
    request({"https://api.remanga.org/api/activity/votes/", HTTPMethod::post,
             commentVoteBody(id, like).dump(), authorization});
    return true;
  }, std::move(done));
}
void Services::comments(std::string id, bool chapter,
                        Completion<std::vector<Comment>> done, int page,
                        int count) {
  const std::string target = chapter ? "chapter&chapter_page=-1" : "title";
  apiGet(commentsAPI + "?mode=threads&target_type=" + target +
             "&target_id=" + encode(id) + "&ordering=-id&count=" +
             std::to_string(count) + "&page=" + std::to_string(page),
         parseComments, std::move(done));
}
void Services::commentReplies(std::string id,
                              Completion<std::vector<Comment>> done, int page,
                              int count) {
  apiGet(commentsAPI + "?mode=threads&reply_to_id=" + encode(id) +
             "&count=" + std::to_string(count) + "&page=" + std::to_string(page),
         parseComments, std::move(done));
}
void Services::tags(Completion<std::vector<Tag>> done) {
  apiGet("https://api.remanga.org/api/forms/titles/"
         "?get=genres&get=categories&get=types&get=status&get=age_limit",
         [](const Json &envelope) {
    std::vector<Tag> tags;
    const auto &j = envelope.at("content");
    for (const auto &kind : {"genres", "categories", "types", "status", "age_limit"})
      if (j.contains(kind) && j[kind].is_array())
        for (const auto &t : j[kind])
          tags.push_back({stringValue(t, "id"), stringValue(t, "name"), kind});
    return tags;
  }, std::move(done));
}
void Services::image(std::string url,
                     Completion<std::shared_ptr<NXKit::UIImage>> done) {
  if (url.empty()) {
    done({nullptr, "Нет изображения"});
    return;
  }
  if (auto it = _images.find(url); it != _images.end()) {
    done({it->second.image, {}});
    return;
  }
  if (auto it = _pendingImages.find(url); it != _pendingImages.end()) {
    it->second.push_back(std::move(done));
    return;
  }
  _pendingImages[url].push_back(std::move(done));
  const auto fallback = _fallbacks.contains(url) ? _fallbacks.at(url) : "";
  work([this, url, fallback] {
    Result<std::shared_ptr<NXKit::UIImage>> r;
    try {
      const auto bytes = cachedBytes(url, fallback);
      r.value = NXKit::UIImage::fromData(
          std::make_shared<NXKit::NXData>(bytes.data(), bytes.size()), 1);
      if (!r.value || r.value->size().width <= 0 || r.value->size().height <= 0) {
        r.value.reset();
        r.error = "Изображение не поддерживается";
        std::error_code ignored;
        fs::remove(cachePath(url), ignored);
        fs::remove(cachePath(url).string() + ".json", ignored);
      }
    } catch (const std::exception &e) {
      r.error = e.what();
    }
    onMain([this, url, r = std::move(r)] {
      if (r.value) {
        const size_t cost = static_cast<size_t>(r.value->size().width *
                                                r.value->size().height * 4);
        while (!_imageOrder.empty() && _imageBytes + cost > 64 * 1024 * 1024) {
          auto old = _imageOrder.front();
          _imageOrder.pop_front();
          _imageBytes -= _images[old].bytes;
          _images.erase(old);
        }
        if (cost <= 64 * 1024 * 1024) {
          _imageOrder.push_back(url);
          _images.emplace(url, CachedImage{r.value, cost});
          _imageBytes += cost;
        }
      }
      auto callbacks = std::move(_pendingImages.at(url));
      _pendingImages.erase(url);
      for (auto &callback : callbacks)
        callback(r);
    });
  });
}
void Services::imageColors(
    const std::shared_ptr<NXKit::UIImage> &image,
    std::function<void(std::optional<UIImageColors>)> done) {
  // Copy the immutable raster and density before entering an asset worker.
  const auto pixels = image && image->cgImage() ? image->cgImage()->pointee : nullptr;
  const auto context = NXKit::SkiaCtx::main();
  const auto scale = context ? context->getScaleFactor() : 1;
  work([pixels, scale, done = std::move(done)] {
    auto palette = getColors(pixels, scale);
    onMain([done, palette = std::move(palette)] { done(palette); });
  });
}
void Services::download(Manga manga, Chapter chapter,
                        std::function<void(size_t, size_t)> progress,
                        Completion<bool> done) {
  if (!_activeDownloads.insert(chapter.id).second) {
    done({false, "Эта глава уже загружается"});
    return;
  }
  work([this, manga = std::move(manga), chapter = std::move(chapter),
        authorization = bearer(_accessToken),
        progress = std::move(progress), done = std::move(done)] {
    Result<bool> r;
    try {
      const auto url = api + "titles/chapters/" + encode(chapter.id) + "/";
      auto pages = parsePages(requestJSON({url, HTTPMethod::get, {}, authorization}));
      if (pages.empty())
        throw std::runtime_error("Глава не содержит страниц");
      Json manifest = Json::array();
      size_t count = 0;
      for (const auto &p : pages) {
        cachedBytes(p.url, p.fallbackURL);
        manifest.push_back(
            {{"url", p.url}, {"width", p.width}, {"height", p.height}});
        ++count;
        onMain([progress, count, total = pages.size()] {
          progress(count, total);
        });
      }
      writeJSON(manifestPath(chapter.id), manifest);
      r.value = true;
    } catch (const std::exception &e) {
      r.error = e.what();
    }
    onMain([this, manga, chapter, done, r] {
      _activeDownloads.erase(chapter.id);
      if (r) {
        auto &items = _state["downloads"];
        items.erase(std::remove_if(items.begin(), items.end(),
                                   [&](auto &c) {
                                     return stringValue(c, "id") == chapter.id;
                                   }),
                    items.end());
        auto j = chapterJSON(chapter);
        j["manga"] = mangaJSON(manga);
        items.push_back(j);
        flush();
      }
      done(r);
    });
  });
}
void Services::flush() {
  try {
    writeJSON(_root / "library.json", _state);
  } catch (const std::exception &e) {
    SDL_Log("Library save failed: %s", e.what());
  }
}
void Services::remember(const Manga &manga, const Chapter &chapter,
                        size_t page) {
  rememberReading(_state, {manga, chapter, page});
  flush();
}
std::vector<Reading> Services::history() const {
  std::vector<Reading> out;
  for (const auto &r : _state["history"])
    try {
      out.push_back({parseManga(r.at("manga")), parseChapter(r.at("chapter")),
                     r.value("page", size_t(0))});
    } catch (...) {
    }
  return out;
}
std::optional<Reading> Services::reading(const std::string &id) const {
  for (const auto &r : history())
    if (r.manga.id == id)
      return r;
  return {};
}
void Services::removeHistory(const std::string &id) {
  auto &history = _state["history"];
  history.erase(std::remove_if(history.begin(), history.end(),
                               [&](const auto &record) {
                                 return record.is_object() &&
                                        record.contains("manga") &&
                                        stringValue(record["manga"], "id") ==
                                            id;
                               }),
                history.end());
  flush();
}
void Services::clearHistory() {
  _state["history"] = Json::array();
  flush();
}
bool Services::isDownloaded(const std::string &id) const {
  for (const auto &c : _state["downloads"])
    if (stringValue(c, "id") == id)
      return true;
  return false;
}
std::vector<Manga> Services::downloads() const {
  std::set<std::string> seen;
  std::vector<Manga> out;
  for (const auto &c : _state["downloads"]) {
    auto m = parseManga(c.at("manga"));
    if (seen.insert(m.id).second)
      out.push_back(m);
  }
  return out;
}
std::vector<Chapter> Services::downloadedChapters(const std::string &id) const {
  std::vector<Chapter> out;
  for (const auto &c : _state["downloads"])
    if (stringValue(c.at("manga"), "id") == id)
      out.push_back(parseChapter(c));
  return out;
}
void Services::removeDownload(const std::string &id) {
  const auto removed = readJSON(manifestPath(id), Json::array());
  auto &items = _state["downloads"];
  items.erase(
      std::remove_if(items.begin(), items.end(),
                     [&](auto &c) { return stringValue(c, "id") == id; }),
      items.end());
  fs::remove(manifestPath(id));
  std::set<std::string> shared;
  for (const auto &c : items)
    for (const auto &p :
         readJSON(manifestPath(stringValue(c, "id")), Json::array()))
      shared.insert(stringValue(p, "url"));
  for (const auto &p : removed) {
    auto url = stringValue(p, "url");
    if (shared.contains(url))
      continue;
    std::error_code error;
    fs::remove(cachePath(url), error);
    fs::remove(cachePath(url).string() + ".json", error);
  }
  flush();
}
int Services::tint() const { return _state.value("tint", 0); }
void Services::setTint(int tint) {
  _state["tint"] = tint;
  flush();
}
} // namespace ReManga

namespace ReManga {
NXKit::UIColor Services::tintColor() const {
  if (_state.contains("tintRGBA") && _state["tintRGBA"].is_number_unsigned())
    return NXKit::UIColor(static_cast<int>(_state["tintRGBA"].get<uint32_t>()));
  const std::vector<NXKit::UIColor> old = {
      NXKit::UIColor::systemBlue,   NXKit::UIColor::systemTeal,
      NXKit::UIColor::systemPurple, NXKit::UIColor::systemPink,
      NXKit::UIColor::systemOrange, NXKit::UIColor::systemGreen};
  return old[std::clamp(tint(), 0, 5)];
}
void Services::setTintColor(NXKit::UIColor color) {
  _state["tintRGBA"] = color.raw();
  flush();
}
std::string Services::backendKey() const {
  return _state.value("backendKey", std::string("remanga"));
}
void Services::setBackendKey(std::string key) {
  _state["backendKey"] = std::move(key);
  flush();
}
} // namespace ReManga

namespace ReManga {
void Services::similarTitles(std::string slug,
                             Completion<std::vector<Manga>> completion) {
  apiGet(api + "titles/" + encode(slug) + "/similar/?count=10",
         [](const Json &json) {
    std::vector<Manga> titles;
    if (!json.empty())
      for (const auto &item : json.at("results"))
        titles.push_back(parseManga(item.at("title")));
    return titles;
  }, std::move(completion));
}
} // namespace ReManga
