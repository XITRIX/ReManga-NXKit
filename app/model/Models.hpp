#pragma once
#include "Api/Models/ApiMangaBookmarkModel.h"
#include "Api/Models/ApiMangaUserModel.h"
#include <json.hpp>
#include <optional>
#include <string>
#include <vector>

namespace ReManga {
using Json = nlohmann::json;
struct Tag {
  std::string id, name, kind;
};
struct Translator {
  std::string title, type, imagePath;
};
struct Branch {
  std::string id, name;
  int count = 0;
  std::vector<Translator> translators;
};
struct Manga {
  std::string id, slug, title, subtitle, cover, description, rating, type,
      status, year;
  std::vector<Tag> tags;
  std::vector<Branch> branches;
  std::string detailsSubtitle, descriptionHTML, likes, sees, bookmarkCount;
  std::vector<Translator> translators;
  std::string bookmarkType, bookmarkName;
  int bookmarkViewState = 0;
};
struct Chapter {
  std::string id, number, name, date;
  bool paid = false;
  std::string tome, team;
  bool isReaded = false, isLiked = false, isAvailable = true;
  int likes = 0;
  std::optional<std::string> price;
  std::string title() const;
};
struct Page {
  std::string url;
  double width = 1, height = 1;
  std::string fallbackURL;
};
float readerPageHeight(float columnWidth, float imageWidth, float imageHeight,
                       float displayScale);
struct CatalogPage {
  std::vector<Manga> items;
  bool hasNext = false;
};
struct BookmarkLibrary {
  std::vector<ApiMangaBookmarkModel> types;
  std::vector<Manga> items;
};
struct ChapterList {
  std::vector<Chapter> items;
  bool hasNext = false;
};
struct Comment {
  std::string user, text, date;
  std::string id, image, html;
  int score = 0, childrenCount = 0, hierarchy = 0;
  bool isPinned = false;
  std::optional<bool> isLiked;
};
struct Reading {
  Manga manga;
  Chapter chapter;
  size_t page = 0;
};

std::string stringValue(const Json &, const std::string &,
                        std::string fallback = {});
std::string resolveURL(const std::string &path,
                       const std::string &base = "https://remanga.org/");
std::string plainText(const std::string &html);
std::string encode(const std::string &value);
Manga parseManga(const Json &);
CatalogPage parseCatalog(const Json &);
std::string parseEmailAccessToken(const Json &);
ApiMangaUserModel parseAccount(const Json &);
std::vector<ApiMangaBookmarkModel> parseBookmarkTypes(const Json &);
CatalogPage parseBookmarks(const Json &);
Json chapterPurchaseBody(const std::string &id);
Json chapterVoteBody(const std::string &id);
Json commentVoteBody(const std::string &id, bool like);
Json bookmarkRequestBody(const std::string &title, const std::optional<std::string> &type);
ChapterList parseChapters(const Json &);
std::vector<Page> parsePages(const Json &);
std::vector<Comment> parseComments(const Json &);
Json mangaJSON(const Manga &);
Json chapterJSON(const Chapter &);
Chapter parseChapter(const Json &);
void rememberReading(Json &state, const Reading &reading);

struct GridGeometry {
  size_t columns = 3;
  double margin = 16, gap = 16, itemWidth = 0, itemHeight = 0;
  static GridGeometry make(double width, double margin);
  double height(size_t count) const;
};
} // namespace ReManga
