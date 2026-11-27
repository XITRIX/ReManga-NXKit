#pragma once
#include "Classes/Impls/MvvmViewModel.h"
#include <UICollectionLayoutListConfiguration.h>
namespace ReManga {
struct MvvmCollectionSectionModel {
  using Style = NXKit::UICollectionLayoutListConfiguration::Appearance;
  std::string id, header;
  Style style = Style::plain;
  bool showsSeparators = true;
  std::optional<NXKit::UIColor> backgroundColor;
  std::vector<std::shared_ptr<MvvmViewModel>> items;
};
} // namespace ReManga
