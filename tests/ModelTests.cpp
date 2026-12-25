#include "model/Models.hpp"
#include "services/Http.hpp"
#include "services/ImageCache.hpp"
#include <chrono>
#include <set>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace ReManga;
void check(bool value, const char *message) {
  if (!value)
    throw std::runtime_error(message);
}
Json fixture(const char *name) {
  std::ifstream f(std::string(FIXTURE_PATH) + "/" + name);
  Json j;
  f >> j;
  return j;
}
void testImageCache() {
  namespace fs = std::filesystem;
  const auto dir = fs::temp_directory_path() /
      ("remanga-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  check(fs::create_directory(dir), "create temporary cache");
  struct Cleanup {
    fs::path path;
    ~Cleanup() { std::error_code ec; fs::remove_all(path, ec); }
  } cleanup{dir};
  const auto now = fs::file_time_type::clock::now();
  for (auto name : {"pinned", "old", "new"}) {
    std::ofstream(dir / name) << "1234";
    std::ofstream(dir / (std::string(name) + ".json")) << "metadata";
  }
  std::ofstream(dir / "pending.tmp") << "pending";
  fs::last_write_time(dir / "pinned", now - std::chrono::hours(2));
  fs::last_write_time(dir / "old", now - std::chrono::hours(1));
  int reads = 0;
  auto pins = [&] { ++reads; return std::set<std::string>{"pinned"}; };
  trimImageCache(dir, 12, pins);
  check(reads == 0 && fs::exists(dir / "old"), "skip maintenance at budget");
  trimImageCache(dir, 8, pins);
  check(reads == 1 && !fs::exists(dir / "old") && !fs::exists(dir / "old.json"),
        "evict oldest unpinned payload and sidecar");
  check(fs::exists(dir / "new") && fs::exists(dir / "pending.tmp"),
        "retain newer and in-flight files");
  trimImageCache(dir, 0, pins);
  check(fs::exists(dir / "pinned") && fs::exists(dir / "pinned.json"),
        "retain downloads even when over budget");
}
int main() {
  try {
    testImageCache();
    auto catalog = parseCatalog(fixture("catalog.json"));
    check(catalog.items.size() == 3, "v2 catalog count");
    check(catalog.hasNext, "v2 pagination");
    check(catalog.items.front().slug == "solo-leveling_", "details uses slug");
    check(catalog.items.front().cover.starts_with("https://remanga.org/media/"),
          "cover URL resolution");
    auto duplicated = fixture("catalog.json");
    duplicated["results"].push_back(duplicated["results"][0]);
    check(parseCatalog(duplicated).items.size() == 3,
          "stable ID deduplication");
    bool threw = false;
    try {
      parseCatalog(Json::object());
    } catch (...) {
      threw = true;
    }
    check(threw, "reject malformed envelope");
    auto manga = parseManga(fixture("details.json"));
    check(manga.id == "2060" && !manga.branches.empty(), "detail and branch");
    auto restored = parseManga(mangaJSON(manga));
    check(restored.title == manga.title && restored.slug == manga.slug,
          "library round trip");
    const auto account = parseAccount(Json{{"id", 100}, {"username", "Читатель"},
        {"avatar", {{"mid", "/media/avatar.webp"}}}, {"balance", "14.5"}});
    check(account.id == "100" && account.image == "https://remanga.org/media/avatar.webp" &&
          account.currency == "14.5 монет", "decode the current account");
    check(parseEmailAccessToken(Json{{"content", {{"access_token", "fixture-token"}}}}) ==
          "fixture-token", "decode the email login envelope");
    bool badToken = false;
    try {
      parseEmailAccessToken(Json{{"content", {{"access_token", "invalid\nvalue"}}}});
    } catch (const std::exception &) {
      badToken = true;
    }
    check(badToken, "reject a malformed bearer token");
    const auto types = parseBookmarkTypes(Json{{"results", {{{"id", 4}, {"name", "Читаю"}}}}});
    const auto bookmarks = parseBookmarks(Json{
        {"results", {{{"title", {{"id", 2060}, {"dir", "solo-leveling_"},
                                {"main_name", "Поднятие уровня"}}},
                     {"type", 4}, {"view_state", 2}}}},
        {"meta", {{"page", 1}, {"total_pages", 2}}}});
    check(bookmarks.hasNext && bookmarks.items.size() == 1 &&
          bookmarks.items[0].bookmarkType == types.front().id && bookmarks.items[0].bookmarkViewState == 2,
          "decode bookmark status and metadata pagination");
    check(bookmarkRequestBody("2060", "4") == Json{{"title", 2060}, {"type", 4}} &&
          bookmarkRequestBody("2060", std::nullopt) == Json{{"title", "2060"}},
          "add and remove use the source API's distinct title encodings");
    check(!HTTPRequest{"https://api.remanga.org/api/v2/users/current/", HTTPMethod::get, {}, "bearer fixture-token"}.allowsRedirects() &&
          !HTTPRequest{"https://api.remanga.org/api/users/login/", HTTPMethod::post}.allowsRedirects() &&
          HTTPRequest{"https://images.example/cover.webp"}.allowsRedirects(),
          "only ordinary GET requests may follow redirects");
    auto chapters = parseChapters(fixture("chapters.json"));
    check(chapters.items.size() == 38 && !chapters.hasNext,
          "chapter pagination");
    check(chapters.items.back().id == "120199", "chapter stable identity");
    auto chapter = chapters.items.back();
    check(chapterVoteBody(chapter.id) ==
              Json{{"type", "chapters"}, {"data", {{"vote_type", 0}, {"chapter", 120199}}}},
          "chapter likes toggle a numeric chapter vote");
    const auto liked = parseChapter({{"id", 1}, {"rated", true}, {"score", 42}});
    check(liked.isLiked && liked.likes == 42 && parseChapter(chapterJSON(liked)).isLiked,
          "chapter likes survive serialization");
    check(parseChapter(chapterJSON(chapter)).title() == chapter.title(),
          "chapter round trip");
    const auto access = parseChapters(Json{{"results", {
        Json{{"id", 1}, {"is_paid", true}, {"is_bought", true}, {"price", 10}},
        Json{{"id", 2}, {"is_paid", true}, {"is_bought", false}, {"price", 10}},
        Json{{"id", 3}, {"is_paid", false}}
    }}});
    check(access.items.size() == 3 && access.items[0].isAvailable &&
              access.items[0].paid && access.items[0].price &&
              !access.items[1].isAvailable && access.items[2].isAvailable,
          "the chapter list unlocks a purchased chapter and keeps unpurchased chapters locked");
    Json library = Json::object();
    rememberReading(library, {manga, chapter, 2});
    check(library["history"].size() == 1 && library["history"][0].is_object(),
          "history inserts one object, not separate key/value arrays");
    rememberReading(library, {manga, chapter, 7});
    auto loaded = Json::parse(library.dump());
    check(loaded["history"].size() == 1 && loaded["history"][0]["page"] == 7,
          "history updates and persists the latest page");
    library["history"].push_back(Json::array({"corrupt", "legacy record"}));
    rememberReading(library, {manga, chapter, 9});
    check(library["history"].size() == 1, "recover malformed history records");
    auto pages = parsePages(Json{
        {"server", {{"link", "https://img.example/volume/"}}},
        {"pages",
         Json::array({Json::array({Json{{"link", "first.webp"},
                                        {"width", 800},
                                        {"height", 1200}},
                                   Json{{"link", "strip.webp"},
                                        {"width", 931},
                                        {"height", 1}}}),
                      Json::array({Json{{"link", "/second.webp"},
                                        {"width", 800},
                                        {"height", 600}},
                                   Json{{"link", "bad"},
                                        {"width", 0},
                                        {"height", 10}}})})}});
    check(pages.size() == 3 && pages[1].width == 931 && pages[1].height == 1,
          "keep thin strips and reject invalid dimensions across page groups");
    check(pages[0].url == "https://img.example/volume/first.webp" &&
              pages[2].url == "https://img.example/second.webp",
          "reader server URL resolution and page order");
    for (float scale : {1.f, 2.f, 3.f}) {
      check(readerPageHeight(430, pages[1].width, pages[1].height, scale) ==
                1.f / scale,
            "a one-pixel chapter strip must not collapse to zero height");
      check(readerPageHeight(320, 640, 1, scale) == 1.f / scale,
            "a half-point strip rounds to even zero before the pixel minimum");
      check(readerPageHeight(430, 931, 3919, scale) == 1810 &&
                readerPageHeight(320, 640, 5, scale) == 2 &&
                readerPageHeight(320, 640, 7, scale) == 4,
            "ordinary pages retain nearest-even point sizing");
    }
    auto alternate = parsePages(Json{
        {"server",
         {{"link", "https://primary.example/"},
          {"fallback_link", "https://alternate.example/"}}},
        {"pages",
         Json::array({Json::array({Json{
             {"link", "pages/1.webp"}, {"width", 800}, {"height", 1200}}})})}});
    check(alternate.size() == 1 && alternate[0].fallbackURL ==
                                       "https://alternate.example/pages/1.webp",
          "API-declared HTTPS page fallback");
    check(resolveURL("http://unsafe.invalid").empty() &&
              resolveURL("file://local").empty(),
          "reject insecure schemes");
    check(encode("<29.04.2026>hello world") == "%3C29.04.2026%3Ehello%20world",
          "encode slugs");
    check(encode("манга") == "%D0%BC%D0%B0%D0%BD%D0%B3%D0%B0",
          "encode UTF-8 query");
    check(plainText("<p>A &amp; B</p><br/>C") == "A & B\n\nC",
          "description HTML conversion");
    check(parseComments(Json{{"next", nullptr}, {"results", Json::array()}}).empty(),
          "empty v3 comments page");
    auto encodedComment = parseComments(Json::array({
        {{"id", 1}, {"text", "&lt;p dir=&quot;ltr&quot;&gt;Спасибо&lt;/p&gt;"}}
    }));
    check(encodedComment.size() == 1 &&
              encodedComment[0].html == "<p dir=\"ltr\">Спасибо</p>" &&
              encodedComment[0].text == "Спасибо\n",
          "ReManga comments decode escaped markup before attributed import");
    for (double width : {320., 393., 430., 599., 600., 1024., 1280.}) {
      auto g = GridGeometry::make(width, 16);
      check(g.columns == (width < 600 ? 3 : 5),
            "adaptive reference column count");
      check(2 * g.margin + g.columns * g.itemWidth + (g.columns - 1) * g.gap <=
                width,
            "grid fits current bounds");
      check(g.height(0) == 0 && g.height(g.columns + 1) > g.itemHeight,
            "empty and wrapped grid");
    }
    int attempts = 0;
    auto recovered = requestWithRetry([&]() -> HTTPResponse {
      if (++attempts < 3)
        throw HTTPTransportError("handshake", true);
      return {200, {}};
    });
    check(recovered.status == 200 && attempts == 3,
          "transient transport retry recovers within bound");
    attempts = 0;
    bool permanent = false;
    try {
      requestWithRetry([&]() -> HTTPResponse {
        ++attempts;
        throw HTTPTransportError("permanent", false);
      });
    } catch (const HTTPTransportError &) {
      permanent = true;
    }
    check(permanent && attempts == 1,
          "permanent transport errors are not retried");
    attempts = 0;
    bool exhausted = false;
    try {
      requestWithRetry([&]() -> HTTPResponse {
        ++attempts;
        throw HTTPTransportError("handshake", true);
      });
    } catch (const HTTPTransportError &) {
      exhausted = true;
    }
    check(exhausted && attempts == 3,
          "transport retries stop after three attempts");
    attempts = 0;
    auto denied = requestWithRetry([&] {
      ++attempts;
      return HTTPResponse{403, {}};
    });
    check(denied.status == 403 && attempts == 1,
          "HTTP access restrictions are not retried");
    std::cout << "PASS: catalog, details, chapters, page geometry, "
                 "persistence, URLs, UTF-8 and responsive grid\n";
  } catch (const std::exception &e) {
    std::cerr << "FAIL: " << e.what() << '\n';
    return 1;
  }
}
