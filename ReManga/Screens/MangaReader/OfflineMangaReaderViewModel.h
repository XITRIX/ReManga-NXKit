#pragma once
#include "MangaReaderViewModel.h"
namespace ReManga {
class OfflineMangaReaderViewModel : public MangaReaderViewModel {
public:
  OfflineMangaReaderViewModel(std::shared_ptr<Services> s, Manga m,
                              std::vector<Chapter> c, size_t i, size_t page = 0)
      : MangaReaderViewModel(std::move(s), std::move(m), std::move(c), i, true,
                             page) {}
};
} // namespace ReManga
