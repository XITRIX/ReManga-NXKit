#pragma once
#include "MvvmCollectionViewDataSource.h"
#include <UICollectionViewCompositionalLayout.h>
namespace ReManga {
class MvvmCollectionViewLayout
    : public NXKit::UICollectionViewCompositionalLayout {
public:
  explicit MvvmCollectionViewLayout(
      std::shared_ptr<MvvmCollectionViewDataSource> source,
      NXKit::UICollectionLayoutListConfiguration::HeaderMode headerMode =
          NXKit::UICollectionLayoutListConfiguration::HeaderMode::supplementary)
      : UICollectionViewCompositionalLayout(
            [weak = std::weak_ptr<MvvmCollectionViewDataSource>(source),
             headerMode](int index, const auto &environment) {
              auto source = weak.lock();
              if (!source)
                return std::shared_ptr<NXKit::NSCollectionLayoutSection>{};
              auto section = source->snapshot().sectionIdentifiers().at(index);
              NXKit::UICollectionLayoutListConfiguration configuration(
                  section->style);
              if (section->backgroundColor)
                configuration.setBackgroundColor(section->backgroundColor);
              configuration.setShowsSeparators(section->showsSeparators);
              configuration.leadingSwipeActionsConfigurationProvider =
                  source->leadingSwipeActionsConfigurationProvider;
              configuration.trailingSwipeActionsConfigurationProvider =
                  source->trailingSwipeActionsConfigurationProvider;
              configuration.setHeaderMode(
                  section->header.empty()
                      ? NXKit::UICollectionLayoutListConfiguration::HeaderMode::
                            none
                      : headerMode);
              return NXKit::NSCollectionLayoutSection::list(configuration,
                                                            environment);
            }) {}

private:
  // Sections come from the snapshot and their rows fit the available width.
  bool invalidatesOnViewportHeightChange() const override { return false; }
};
} // namespace ReManga
