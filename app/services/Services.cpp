#include "Services.hpp"
#include "Http.hpp"
#include <DispatchQueue.h>
#include <SDL3/SDL_log.h>
#include <fstream>
#include <set>
#include <sstream>

namespace ReManga {
namespace fs = std::filesystem;
namespace {
const std::string api = "https://api.remanga.org/api/v2/";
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
Services::Services(fs::path root, Transport transport)
    : _root(std::move(root)), _transport(std::move(transport)),
      _state(readJSON(_root / "library.json")) {
  if (!_state.is_object())
    _state = Json::object();
  fs::create_directories(_root / "cache");
  fs::create_directories(_root / "downloads");
  for (const char *field : {"history", "bookmarks", "downloads"})
    if (!_state.contains(field) || !_state[field].is_array())
      _state[field] = Json::array();
  trimCache();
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
  if (!url.starts_with("https://"))
    throw std::runtime_error("Требуется защищённое соединение");
  auto response = requestWithRetry([&] { return _transport(url); });
  auto code = response.status;
  if (code == 401 || code == 403)
    throw std::runtime_error(
        "Требуется вход или доступ к этой главе ограничен");
  if (code < 200 || code >= 300)
    throw std::runtime_error("Сервер вернул HTTP " + std::to_string(code));
  return std::move(response.bytes);
}
Json Services::requestJSON(const std::string &url) {
  auto bytes = request(url);
  if (bytes.empty())
    return Json::array();
  return Json::parse(
      reinterpret_cast<const char *>(bytes.data()),
      reinterpret_cast<const char *>(bytes.data() + bytes.size()));
}
fs::path Services::cachePath(const std::string &url) const {
  return _root / "cache" / key(url);
}
fs::path Services::manifestPath(const std::string &id) const {
  return _root / "downloads" / (key(id) + ".json");
}
std::vector<std::byte> Services::cachedBytes(const std::string &url,
                                             const std::string &fallback) {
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
void Services::trimCache() {
  std::set<std::string> pinned;
  for (const auto &chapter : _state["downloads"])
    for (const auto &p :
         readJSON(manifestPath(stringValue(chapter, "id")), Json::array()))
      pinned.insert(cachePath(stringValue(p, "url")).filename().string());
  std::vector<fs::directory_entry> files;
  uintmax_t size = 0;
  for (const auto &e : fs::directory_iterator(_root / "cache"))
    if (e.is_regular_file() && e.path().extension().empty()) {
      files.push_back(e);
      size += e.file_size();
    }
  std::sort(files.begin(), files.end(), [](auto &a, auto &b) {
    return a.last_write_time() < b.last_write_time();
  });
  for (const auto &e : files) {
    if (size <= 256 * 1024 * 1024)
      break;
    if (pinned.contains(e.path().filename().string()))
      continue;
    size -= e.file_size();
    fs::remove(e.path());
    fs::remove(e.path().string() + ".json");
  }
}
void Services::catalog(int page, std::string query, std::string sort,
                       std::vector<Tag> filters, Completion<CatalogPage> done) {
  work([this, page, query = std::move(query), sort = std::move(sort),
        filters = std::move(filters), done = std::move(done)] {
    Result<CatalogPage> r;
    try {
      std::string url =
          api + (query.empty()
                     ? "search/catalog/?count=30&ordering=-" + encode(sort)
                     : "search/?count=30&field=titles&query=" + encode(query));
      url += "&page=" + std::to_string(page);
      for (const auto &f : filters)
        url += "&" + encode(f.kind) + "=" + encode(f.id);
      r.value = parseCatalog(requestJSON(url));
    } catch (const std::exception &e) {
      r.error = e.what();
    }
    onMain([done, r = std::move(r)]() mutable { done(std::move(r)); });
  });
}
void Services::details(Manga manga, Completion<Manga> done) {
  work([this, manga = std::move(manga), done = std::move(done)] {
    Result<Manga> r;
    try {
      auto json = requestJSON(api + "titles/" + encode(manga.slug) + "/");
      r.value = parseManga(json);
      if (json.contains("cover") && json["cover"].is_object())
        r.value.cover = resolveURL(stringValue(
            json["cover"], "high", stringValue(json["cover"], "mid")));
    } catch (const std::exception &e) {
      r.error = e.what();
    }
    onMain([done, r = std::move(r)]() mutable { done(std::move(r)); });
  });
}
void Services::chapters(std::string branch, int page,
                        Completion<ChapterList> done) {
  work([this, branch = std::move(branch), page, done = std::move(done)] {
    Result<ChapterList> r;
    try {
      r.value = parseChapters(
          requestJSON(api + "titles/chapters/?branch_id=" + encode(branch) +
                      "&ordering=-index&user_data=1&count=30&page=" +
                      std::to_string(page)));
    } catch (const std::exception &e) {
      r.error = e.what();
    }
    onMain([done, r = std::move(r)]() mutable { done(std::move(r)); });
  });
}
void Services::pages(std::string chapter, bool offline,
                     Completion<std::vector<Page>> done) {
  work([this, chapter = std::move(chapter), offline, done = std::move(done)] {
    Result<std::vector<Page>> r;
    try {
      if (offline) {
        auto j = readJSON(manifestPath(chapter), Json::array());
        for (const auto &p : j)
          r.value.push_back({p.at("url"), p.at("width"), p.at("height")});
        if (r.value.empty())
          throw std::runtime_error("Глава не загружена");
      } else
        r.value = parsePages(
            requestJSON(api + "titles/chapters/" + encode(chapter) + "/"));
    } catch (const std::exception &e) {
      r.error = e.what();
    }
    onMain([this, done, r = std::move(r)]() mutable {
      if (r)
        for (const auto &p : r.value)
          if (!p.fallbackURL.empty())
            _fallbacks[p.url] = p.fallbackURL;
      done(std::move(r));
    });
  });
}
void Services::comments(std::string id, bool chapter,
                        Completion<std::vector<Comment>> done, int page,
                        int count) {
  work(
      [this, id = std::move(id), chapter, page, count, done = std::move(done)] {
        Result<std::vector<Comment>> r;
        try {
          r.value = parseComments(requestJSON(
              api + "activity/comments/?" +
              (chapter ? "chapter_id=" : "title_id=") + encode(id) +
              "&chapter_page=-1&ordering=-id&count=" + std::to_string(count) +
              "&page=" + std::to_string(page)));
        } catch (const std::exception &e) {
          r.error = e.what();
        }
        onMain([done, r = std::move(r)]() mutable { done(std::move(r)); });
      });
}
void Services::commentReplies(std::string id,
                              Completion<std::vector<Comment>> done, int page,
                              int count) {
  work([this, id = std::move(id), done = std::move(done), page, count] {
    Result<std::vector<Comment>> result;
    try {
      result.value = parseComments(
          requestJSON(api + "activity/comments/?reply_to=" + encode(id) +
                      "&ordering=-id&count=" + std::to_string(count) +
                      "&page=" + std::to_string(page)));
    } catch (const std::exception &error) {
      result.error = error.what();
    }
    onMain([done, result = std::move(result)]() mutable {
      done(std::move(result));
    });
  });
}
void Services::tags(Completion<std::vector<Tag>> done) {
  work([this, done = std::move(done)] {
    Result<std::vector<Tag>> r;
    try {
      auto envelope = requestJSON(
          "https://api.remanga.org/api/forms/titles/"
          "?get=genres&get=categories&get=types&get=status&get=age_limit");
      const auto &j = envelope.at("content");
      for (const auto &kind :
           {"genres", "categories", "types", "status", "age_limit"})
        if (j.contains(kind) && j[kind].is_array())
          for (const auto &t : j[kind])
            r.value.push_back(
                {stringValue(t, "id"), stringValue(t, "name"), kind});
    } catch (const std::exception &e) {
      r.error = e.what();
    }
    onMain([done, r = std::move(r)]() mutable { done(std::move(r)); });
  });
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
        progress = std::move(progress), done = std::move(done)] {
    Result<bool> r;
    try {
      auto pages = parsePages(
          requestJSON(api + "titles/chapters/" + encode(chapter.id) + "/"));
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
void Services::toggleBookmark(const Manga &manga) {
  auto &items = _state["bookmarks"];
  const bool had = isBookmarked(manga.id);
  items.erase(
      std::remove_if(items.begin(), items.end(),
                     [&](auto &m) { return stringValue(m, "id") == manga.id; }),
      items.end());
  if (!had)
    items.push_back(mangaJSON(manga));
  flush();
}
bool Services::isBookmarked(const std::string &id) const {
  for (const auto &m : _state["bookmarks"])
    if (stringValue(m, "id") == id)
      return true;
  return false;
}
std::vector<Manga> Services::bookmarks() const {
  std::vector<Manga> out;
  for (const auto &m : _state["bookmarks"])
    out.push_back(parseManga(m));
  return out;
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
  work([this, slug = std::move(slug), completion = std::move(completion)] {
    Result<std::vector<Manga>> result;
    try {
      auto bytes =
          request(api + "titles/" + encode(slug) + "/similar/?count=10");
      if (!bytes.empty()) {
        auto json = Json::parse(
            reinterpret_cast<const char *>(bytes.data()),
            reinterpret_cast<const char *>(bytes.data() + bytes.size()));
        for (const auto &item : json.at("results"))
          result.value.push_back(parseManga(item.at("title")));
      }
    } catch (const std::exception &error) {
      result.error = error.what();
    }
    onMain([completion, result = std::move(result)]() mutable {
      completion(std::move(result));
    });
  });
}
} // namespace ReManga
