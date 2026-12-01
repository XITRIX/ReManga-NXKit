#pragma once
#include "Http.hpp"
#include "model/Models.hpp"
#include "UIImageColors.h"
#include <UIKit.h>
#include <condition_variable>
#include <deque>
#include <filesystem>
#include <mutex>
#include <set>
#include <thread>
#include <unordered_map>

namespace ReManga {
template <class T> struct Result {
  T value{};
  std::string error;
  explicit operator bool() const { return error.empty(); }
};
template <class T> using Completion = std::function<void(Result<T>)>;

// This service is an application dependency, not a UIKit networking API.
class Services : public std::enable_shared_from_this<Services> {
public:
  using Transport = std::function<HTTPResponse(const std::string &)>;
  explicit Services(std::filesystem::path root, Transport transport = requestHTTPS);
  ~Services();
  void catalog(int page, std::string query, std::string sort,
               std::vector<Tag> filters, Completion<CatalogPage>);
  void details(Manga manga, Completion<Manga>);
  void similarTitles(std::string slug, Completion<std::vector<Manga>>);
  void chapters(std::string branch, int page, Completion<ChapterList>);
  void pages(std::string chapter, bool offline, Completion<std::vector<Page>>);
  void comments(std::string id, bool chapter, Completion<std::vector<Comment>>,
                int page = 1, int count = 20);
  void commentReplies(std::string, Completion<std::vector<Comment>>,
                      int page = 1, int count = 20);
  void tags(Completion<std::vector<Tag>>);
  void image(std::string url, Completion<std::shared_ptr<NXKit::UIImage>>);
  void imageColors(const std::shared_ptr<NXKit::UIImage> &,
                   std::function<void(std::optional<UIImageColors>)>);
  void download(Manga, Chapter, std::function<void(size_t, size_t)> progress,
                Completion<bool>);
  void removeDownload(const std::string &id);
  void remember(const Manga &, const Chapter &, size_t page);
  std::vector<Reading> history() const;
  std::optional<Reading> reading(const std::string &mangaID) const;
  std::vector<Manga> downloads() const;
  std::vector<Chapter> downloadedChapters(const std::string &mangaID) const;
  bool isDownloaded(const std::string &id) const;
  void clearHistory();
  void removeHistory(const std::string &);
  void toggleBookmark(const Manga &);
  bool isBookmarked(const std::string &) const;
  std::vector<Manga> bookmarks() const;
  NXKit::UIColor tintColor() const;
  void setTintColor(NXKit::UIColor);
  std::string backendKey() const;
  void setBackendKey(std::string);
  int tint() const;
  void setTint(int);
  void flush();
  const std::filesystem::path &root() const { return _root; }

private:
  std::filesystem::path _root;
  const Transport _transport;
  Json _state;
  std::mutex _mutex;
  std::condition_variable _ready;
  std::deque<std::function<void()>> _jobs;
  std::vector<std::thread> _workers;
  bool _stopping = false;
  void work(std::function<void()>);
  std::vector<std::byte> request(const std::string &);
  Json requestJSON(const std::string &);
  std::vector<std::byte> cachedBytes(const std::string &,
                                     const std::string &fallback = {});
  std::filesystem::path cachePath(const std::string &) const;
  std::filesystem::path manifestPath(const std::string &) const;
  void trimCache();
  struct CachedImage {
    std::shared_ptr<NXKit::UIImage> image;
    size_t bytes;
  };
  std::unordered_map<std::string, CachedImage> _images;
  std::deque<std::string> _imageOrder;
  size_t _imageBytes = 0;
  std::unordered_map<std::string,
                     std::vector<Completion<std::shared_ptr<NXKit::UIImage>>>>
      _pendingImages;
  std::set<std::string> _activeDownloads;
  std::unordered_map<std::string, std::string> _fallbacks;
};
} // namespace ReManga
