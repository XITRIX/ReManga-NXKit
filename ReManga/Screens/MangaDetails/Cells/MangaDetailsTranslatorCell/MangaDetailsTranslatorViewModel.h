#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "services/Services.hpp"
namespace ReManga {
class MangaDetailsTranslatorViewModel : public MvvmViewModel {
public:
  Translator model;
  std::shared_ptr<Services> services;
  MangaDetailsTranslatorViewModel(Translator value, std::shared_ptr<Services> s)
      : model(std::move(value)), services(std::move(s)) {}
  std::string reusableId() const override {
    return "MangaDetailsTranslatorCell";
  }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
