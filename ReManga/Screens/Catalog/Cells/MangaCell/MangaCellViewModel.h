#pragma once
#include "Base/BaseViewModel.h"
#include "model/Models.hpp"
#include "services/Services.hpp"
namespace ReManga {
class MangaCellViewModel : public BaseViewModel {
public:
  explicit MangaCellViewModel(Manga value) : model(std::move(value)) {
    prepare(model);
  }
  BehaviorRelay<std::string> img{std::string{}}, id{std::string{}};
  BehaviorRelay<std::optional<std::string>> bookmark{
      std::optional<std::string>{}};
  enum class NewChapterType { free, paid };
  BehaviorRelay<std::optional<NewChapterType>> newChapterType{
      std::optional<NewChapterType>{}};
  Manga model;
  void prepare(const Manga &value) {
    model = value;
    title.accept(value.title);
    img.accept(value.cover);
    id.accept(value.slug);
    bookmark.accept(value.bookmarkName.empty()
        ? std::nullopt : std::optional{value.bookmarkName});
  }
};
} // namespace ReManga
