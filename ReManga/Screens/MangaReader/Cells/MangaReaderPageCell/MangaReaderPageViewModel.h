#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include "services/Services.hpp"
namespace ReManga {
class MangaReaderPageViewModel : public MvvmViewModel {
public:
  MangaReaderPageViewModel(Page p, std::shared_ptr<Services> s)
      : model(std::move(p)), services(std::move(s)),
        imageSize(NXKit::NXSize(model.width, model.height)),
        imageUrl(model.url) {}
  Page model;
  std::shared_ptr<Services> services;
  BehaviorRelay<NXKit::NXSize> imageSize;
  BehaviorRelay<std::string> imageUrl;
  std::string reusableId() const override { return "MangaReaderPageCell"; }
  std::shared_ptr<NXKit::UICollectionViewCell> makeCell() const override;
  void setupCell(const std::shared_ptr<NXKit::UICollectionViewCell> &) override;
};
} // namespace ReManga
