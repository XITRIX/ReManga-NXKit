#include "Models.hpp"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <set>
#include <sstream>

namespace ReManga {
namespace {
bool hasNextPage(const Json &page) {
  if (page.contains("next"))
    return !page["next"].is_null() && page["next"] != false;
  const auto meta = page.find("meta");
  return meta != page.end() && meta->is_object() &&
         meta->value("page", 0) < meta->value("total_pages", 0);
}
const Json &pageResults(const Json &page) {
  const auto &results = page.at("results");
  if (!results.is_array())
    throw std::runtime_error("Некорректный ответ сервера");
  return results;
}
Json numericID(const std::string &value) {
  const auto id = Json::parse(value, nullptr, false);
  if (!id.is_number_integer() || value.find_first_not_of("0123456789") != std::string::npos)
    throw std::runtime_error("Некорректный идентификатор");
  return id;
}
}
std::string stringValue(const Json &j, const std::string &key,
                        std::string fallback) {
  if (!j.is_object() || !j.contains(key) || j[key].is_null())
    return fallback;
  const auto &v = j[key];
  return v.is_string()   ? v.get<std::string>()
         : v.is_number() ? v.dump()
                         : fallback;
}
std::string encode(const std::string &value) {
  std::ostringstream out;
  for (unsigned char c : value) {
    if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~')
      out << c;
    else
      out << '%' << std::uppercase << std::hex << std::setw(2)
          << std::setfill('0') << int(c);
  }
  return out.str();
}
std::string resolveURL(const std::string &path, const std::string &base) {
  if (path.empty())
    return {};
  if (path.starts_with("https://"))
    return path;
  if (path.starts_with("//"))
    return "https:" + path;
  if (path.find("://") != std::string::npos)
    return {}; // No insecure or local URLs from a server.
  const auto scheme = base.find("://");
  if (scheme == std::string::npos || !base.starts_with("https://"))
    return {};
  if (path.front() == '/') {
    const auto end = base.find('/', scheme + 3);
    return base.substr(0, end) + path;
  }
  return base + (base.back() == '/' ? "" : "/") + path;
}
std::string plainText(const std::string &html) {
  std::string out;
  bool tag = false;
  for (size_t i = 0; i < html.size(); ++i) {
    if (html[i] == '<') {
      if (html.compare(i, 3, "<br") == 0 || html.compare(i, 4, "</p>") == 0)
        out += '\n';
      tag = true;
    } else if (html[i] == '>')
      tag = false;
    else if (!tag)
      out += html[i];
  }
  for (const auto &[from, to] :
       std::vector<std::pair<std::string, std::string>>{{"&nbsp;", " "},
                                                        {"&amp;", "&"},
                                                        {"&quot;", "\""},
                                                        {"&#39;", "'"},
                                                        {"&lt;", "<"},
                                                        {"&gt;", ">"}}) {
    size_t at = 0;
    while ((at = out.find(from, at)) != std::string::npos) {
      out.replace(at, from.size(), to);
      at += to.size();
    }
  }
  return out;
}
Manga parseManga(const Json &j) {
  Manga m;
  m.id = stringValue(j, "id");
  m.slug = stringValue(j, "dir", m.id);
  m.title = stringValue(j, "main_name",
                        stringValue(j, "secondary_name", "Без названия"));
  m.subtitle = stringValue(j, "secondary_name");
  if (j.contains("cover") && j["cover"].is_object()) {
    const auto &c = j["cover"];
    m.cover = resolveURL(
        stringValue(c, "mid", stringValue(c, "high", stringValue(c, "low"))));
  }
  m.descriptionHTML = stringValue(j, "description");
  m.description = plainText(m.descriptionHTML);
  m.rating = stringValue(j, "avg_rating", "—");
  m.year = stringValue(j, "issue_year");
  m.likes = stringValue(j, "total_votes", "--");
  m.sees = stringValue(j, "total_views", "--");
  m.bookmarkCount = stringValue(j, "count_bookmarks", "--");
  m.bookmarkType = stringValue(j, "bookmark_type");
  if (j.contains("type"))
    m.type = stringValue(j["type"], "name");
  if (j.contains("status"))
    m.status = stringValue(j["status"], "name");
  m.detailsSubtitle = stringValue(j, "details_subtitle");
  if (m.detailsSubtitle.empty() && j.contains("description")) {
    m.detailsSubtitle = m.subtitle;
    const auto another = stringValue(j, "another_name");
    if (!another.empty()) {
      if (!m.detailsSubtitle.empty())
        m.detailsSubtitle += " / ";
      m.detailsSubtitle += another;
    }
    m.detailsSubtitle += "\n";
    bool first = true;
    for (const auto &part : {m.year, m.type, m.status})
      if (!part.empty()) {
        if (!first)
          m.detailsSubtitle += " ⸱ ";
        m.detailsSubtitle += part;
        first = false;
      }
  }
  for (const auto &[key, kind] :
       std::vector<std::pair<std::string, std::string>>{
           {"genres", "genres"}, {"categories", "categories"}})
    if (j.contains(key) && j[key].is_array())
      for (const auto &t : j[key])
        m.tags.push_back({stringValue(t, "id"), stringValue(t, "name"), kind});
  if (j.contains("branches") && j["branches"].is_array())
    for (const auto &b : j["branches"]) {
      Branch branch{stringValue(b, "id"), "",
                    (b.contains("count_chapters") &&
                             b["count_chapters"].is_number_integer()
                         ? b["count_chapters"].get<int>()
                         : 0)};
      if (b.contains("publishers") && b["publishers"].is_array())
        for (const auto &p : b["publishers"]) {
          if (!branch.name.empty())
            branch.name += " / ";
          branch.name += stringValue(p, "name");
          Translator translator;
          translator.title = stringValue(p, "name");
          if (p.contains("type"))
            translator.type = stringValue(p["type"], "name");
          if (p.contains("cover") && p["cover"].is_object())
            translator.imagePath = resolveURL(
                stringValue(p["cover"], "high", stringValue(p["cover"], "mid")),
                "https://remanga.org/media/");
          branch.translators.push_back(translator);
          m.translators.push_back(translator);
        }
      m.branches.push_back(std::move(branch));
    }
  return m;
}
CatalogPage parseCatalog(const Json &j) {
  if (!j.is_object() || !j.contains("results") || !j["results"].is_array())
    throw std::runtime_error("Некорректный ответ каталога");
  CatalogPage result;
  result.hasNext = hasNextPage(j);
  std::set<std::string> seen;
  for (const auto &item : j["results"]) {
    auto m = parseManga(item);
    if (!m.id.empty() && seen.insert(m.id).second)
      result.items.push_back(std::move(m));
  }
  return result;
}
std::string parseEmailAccessToken(const Json &j) {
  auto token = j.at("content").at("access_token").get<std::string>();
  if (token.empty() || !std::all_of(token.begin(), token.end(), [](unsigned char ch) {
        return ch > 32 && ch < 127;
      }))
    throw std::runtime_error("Некорректный ответ авторизации");
  return token;
}
ApiMangaUserModel parseAccount(const Json &j) {
  ApiMangaUserModel account{stringValue(j, "id"), stringValue(j, "username")};
  if (account.id.empty() || account.username.empty())
    throw std::runtime_error("Некорректный ответ профиля");
  if (const auto avatar = j.find("avatar"); avatar != j.end() && avatar->is_object()) {
    auto url = resolveURL(stringValue(*avatar, "mid",
        stringValue(*avatar, "high", stringValue(*avatar, "low"))));
    if (!url.empty()) account.image = std::move(url);
  }
  const auto balance = Json::parse(stringValue(j, "balance"), nullptr, false);
  if (balance.is_number())
    account.currency = Json(balance.get<double>()).dump() + " монет";
  return account;
}
std::vector<ApiMangaBookmarkModel> parseBookmarkTypes(const Json &j) {
  std::vector<ApiMangaBookmarkModel> types;
  for (const auto &item : pageResults(j)) {
    auto id = stringValue(item, "id");
    auto name = stringValue(item, "name");
    if (id.empty() || name.empty())
      throw std::runtime_error("Некорректный тип закладки");
    types.push_back({std::move(id), std::move(name)});
  }
  return types;
}
CatalogPage parseBookmarks(const Json &j) {
  CatalogPage result;
  result.hasNext = hasNextPage(j);
  for (const auto &entry : pageResults(j)) {
    auto item = parseManga(entry.at("title"));
    if (item.id.empty() || item.slug.empty())
      throw std::runtime_error("Некорректный ответ закладок");
    item.bookmarkType = stringValue(entry, "type");
    item.bookmarkViewState = entry.value("view_state", 0);
    result.items.push_back(std::move(item));
  }
  return result;
}
Json chapterPurchaseBody(const std::string &id) {
  return {{"chapter", numericID(id)}, {"currency", "money"}};
}
Json chapterVoteBody(const std::string &id) {
  return {{"type", "chapters"}, {"data", {{"vote_type", 0}, {"chapter", numericID(id)}}}};
}
Json commentVoteBody(const std::string &id, bool like) {
  return {{"comment", numericID(id)}, {"type", like ? 0 : 1}};
}
Json bookmarkRequestBody(const std::string &title, const std::optional<std::string> &type) {
  if (type)
    return {{"title", numericID(title)}, {"type", numericID(*type)}};
  numericID(title);
  return {{"title", title}};
}
std::string Chapter::title() const {
  return "Глава " + number + (name.empty() ? "" : " — " + name);
}
Chapter parseChapter(const Json &j) {
  auto flag = [&](const char *key) {
    return j.contains(key) && j[key].is_boolean() && j[key].get<bool>();
  };
  Chapter result{stringValue(j, "id"),   stringValue(j, "chapter"),
                 stringValue(j, "name"), stringValue(j, "upload_date"),
                 flag("is_paid"),        stringValue(j, "tome", "0")};
  result.isReaded = flag("viewed");
  result.isLiked = flag("rated");
  result.likes = (j.contains("score") && j["score"].is_number_integer()
                      ? j["score"].get<int>()
                      : 0);
  result.isAvailable = !result.paid || flag("is_bought");
  if (result.paid && j.contains("price") && !j["price"].is_null())
    result.price = stringValue(j, "price");
  if (j.contains("publishers") && j["publishers"].is_array() &&
      !j["publishers"].empty())
    result.team = stringValue(j["publishers"][0], "name");
  if (result.team.empty())
    result.team = stringValue(j, "team");
  return result;
}
ChapterList parseChapters(const Json &j) {
  ChapterList out;
  if (!j.contains("results") || !j["results"].is_array())
    throw std::runtime_error("Некорректный список глав");
  out.hasNext =
      j.contains("next") && !j["next"].is_null() && j["next"] != false;
  for (const auto &c : j["results"]) {
    auto chapter = parseChapter(c);
    if (!chapter.id.empty())
      out.items.push_back(std::move(chapter));
  }
  return out;
}

float readerPageHeight(float columnWidth, float imageWidth, float imageHeight,
                       float displayScale) {
  // Keep the reader's nearest-even point rounding for ordinary pages.
  // A chapter can also contain one-pixel strips. Keep their page indices
  // and give them a drawable height when rounding would collapse them.
  const float pixel = 1.f / std::max(1.f, displayScale);
  if (!(imageWidth > 0 && imageHeight > 0))
    return pixel;
  const float height = std::nearbyint(columnWidth / imageWidth * imageHeight);
  return std::isfinite(height) && height > 0 ? height : pixel;
}

std::vector<Page> parsePages(const Json &j) {
  std::vector<Page> out;
  if (!j.contains("pages") || !j["pages"].is_array())
    throw std::runtime_error("Нет доступных страниц главы");
  const auto base = j.contains("server") ? stringValue(j["server"], "link",
                                                       "https://remanga.org/")
                                         : "https://remanga.org/";
  const auto fallback =
      j.contains("server") ? stringValue(j["server"], "fallback_link") : "";
  for (const auto &group : j["pages"]) {
    if (!group.is_array())
      continue;
    for (const auto &p : group) {
      const double w = p.value("width", 0.0), h = p.value("height", 0.0);
      auto url = resolveURL(stringValue(p, "link"), base);
      if (!url.empty() && std::isfinite(w) && std::isfinite(h) && w > 0 &&
          h > 0) {
        auto link = stringValue(p, "link");
        if (link.starts_with(base))
          link = link.substr(base.size());
        out.push_back(
            {url, w, h, fallback.empty() ? "" : resolveURL(link, fallback)});
      }
    }
  }
  return out;
}
std::vector<Comment> parseComments(const Json &response) {
  const auto &j = response.contains("results") ? response.at("results") : response;
  std::vector<Comment> out;
  if (!j.is_array())
    throw std::runtime_error("Некорректный список комментариев");
  for (const auto &c : j) {
    std::string user = "Читатель";
    if (c.contains("user"))
      user = stringValue(c["user"], "username", user);
    // ReMangaModelExtensions.swift first imports HTML to remove UTF-8 entity
    // encodings, then imports that resulting string as attributed HTML. The
    // endpoint can return escaped markup, so a single pass displays raw tags.
    const auto decoded = plainText(stringValue(c, "text", stringValue(c, "content")));
    Comment model{user,
                  plainText(decoded),
                  stringValue(c, "date", stringValue(c, "created_at"))};
    model.html = decoded;
    model.id = stringValue(c, "id");
    auto number = [&](const char *key) {
      return c.contains(key) && c[key].is_number_integer() ? c[key].get<int>()
                                                           : 0;
    };
    model.score = number("score");
    model.childrenCount = number("count_replies");
    model.isPinned = c.contains("is_pinned") && c["is_pinned"] == true;
    if (c.contains("rated") && c["rated"].is_number_integer())
      model.isLiked = c["rated"] == 0;
    if (c.contains("user") && c["user"].is_object() &&
        c["user"].contains("avatar") && c["user"]["avatar"].is_object()) {
      auto avatar = c["user"]["avatar"];
      model.image = resolveURL(
          stringValue(avatar, "mid",
                      stringValue(avatar, "high", stringValue(avatar, "low"))));
    }
    if (c.contains("date") && c["date"].is_number()) {
      const auto time = std::chrono::system_clock::to_time_t(
          std::chrono::system_clock::now() -
          std::chrono::milliseconds(int64_t(c["date"].get<double>())));
      std::tm tm{};
      localtime_r(&time, &tm);
      char buffer[32];
      std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &tm);
      model.date = buffer;
    }
    out.push_back(std::move(model));
  }
  return out;
}
Json mangaJSON(const Manga &m) {
  return {{"id", m.id},
          {"dir", m.slug},
          {"main_name", m.title},
          {"secondary_name", m.subtitle},
          {"cover", {{"mid", m.cover}}},
          {"description",
           m.descriptionHTML.empty() ? m.description : m.descriptionHTML},
          {"details_subtitle", m.detailsSubtitle},
          {"total_votes", m.likes},
          {"total_views", m.sees},
          {"count_bookmarks", m.bookmarkCount},
          {"avg_rating", m.rating},
          {"issue_year", m.year},
          {"type", {{"name", m.type}}},
          {"status", {{"name", m.status}}}};
}
Json chapterJSON(const Chapter &c) {
  return {{"id", c.id},
          {"chapter", c.number},
          {"name", c.name},
          {"upload_date", c.date},
          {"is_paid", c.paid},
          {"tome", c.tome},
          {"team", c.team},
          {"viewed", c.isReaded},
          {"rated", c.isLiked},
          {"score", c.likes},
          {"is_bought", c.isAvailable && c.paid},
          {"price", c.price ? Json(*c.price) : Json(nullptr)}};
}
void rememberReading(Json &state, const Reading &reading) {
  if (!state.is_object())
    state = Json::object();
  auto &items = state["history"];
  if (!items.is_array())
    items = Json::array();
  items.erase(std::remove_if(items.begin(), items.end(),
                             [&](const auto &record) {
                               return !record.is_object() ||
                                      !record.contains("manga") ||
                                      stringValue(record["manga"], "id") ==
                                          reading.manga.id;
                             }),
              items.end());
  // A typed object is essential: insert(pos, {{...}}) instead selects JSON's
  // initializer-list overload and inserts separate key/value arrays.
  const Json record = {{"manga", mangaJSON(reading.manga)},
                       {"chapter", chapterJSON(reading.chapter)},
                       {"page", reading.page}};
  items.insert(items.begin(), record);
  if (items.size() > 500)
    items.erase(items.begin() + 500, items.end());
}
GridGeometry GridGeometry::make(double width, double margin) {
  GridGeometry g;
  g.columns = width < 600 ? 3 : 5;
  g.margin = std::max(0.0, margin);
  g.gap = g.margin;
  g.itemWidth = std::max(
      1.0,
      std::floor((width - 2 * g.margin - (g.columns - 1) * g.gap) / g.columns));
  g.itemHeight = g.itemWidth * 1.41 + 42;
  return g;
}
double GridGeometry::height(size_t count) const {
  return count ? std::ceil(double(count) / columns) * (itemHeight + 10) - 10
               : 0;
}
} // namespace ReManga
