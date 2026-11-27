#pragma once
#include "Classes/Impls/MvvmCollectionViewListCell.h"
#include "DownloadDetailsChapterViewModel.h"
#include "Utils/Views/RoundProgress/RoundedProgress.h"
namespace ReManga {
class DownloadDetailsChapterCell
    : public MvvmCollectionViewListCell<DownloadDetailsChapterViewModel> {
public:
  DownloadDetailsChapterCell();
  void setup(const std::shared_ptr<DownloadDetailsChapterViewModel> &) override;
  NXKit::NXSize sizeThatFits(NXKit::NXSize) override;
  void layoutSubviews() override;

private:
  std::shared_ptr<NXKit::UILabel> tomeLabel, titleLabel;
  std::shared_ptr<RoundedProgress> progress;
};
} // namespace ReManga
