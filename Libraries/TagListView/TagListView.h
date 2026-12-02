#pragma once
#include <UIKit.h>
namespace ReManga {
class TagView : public NXKit::UIButton {
public:
  std::string title;
};
class TagListView : public NXKit::UIView {
public:
  NXKit::NXFloat marginX = 8, marginY = 8, paddingX = 16, paddingY = 8;
  std::vector<std::shared_ptr<TagView>> tagViews;
  std::function<void(size_t)> tagPressed;
  void removeAllTags() {
    for (auto v : tagViews)
      v->removeFromSuperview();
    tagViews.clear();
    invalidateIntrinsicContentSize();
  }
  std::shared_ptr<TagView> addTag(std::string text) {
    auto tag = NXKit::new_shared<TagView>();
    tag->title = text;
    auto c = NXKit::UIButtonConfiguration::plainButtonConfiguration();
    c.setTitle(text);
    c.setBaseForegroundColor(NXKit::UIColor::label);
    c.setContentInsets({paddingY, paddingX, paddingY, paddingX});
    c.setTitleTextAttributesTransformer([](auto a) {
      a.fontSize = 15;
      a.fontWeight = 400;
      return a;
    });
    tag->setConfiguration(c);
    tag->setBackgroundColor(NXKit::UIColor::tertiarySystemFill);
    const auto index = tagViews.size();
    tag->addAction(
        NXKit::UIAction("",
                        [weak = weak_from_base<TagListView>(), index] {
                          if (auto self = weak.lock(); self && self->tagPressed)
                            self->tagPressed(index);
                        }),
        NXKit::UIControlEvent::primaryActionTriggered);
    tagViews.push_back(tag);
    addSubview(tag);
    invalidateIntrinsicContentSize();
    return tag;
  }
  NXKit::NXSize sizeThatFits(NXKit::NXSize s) override {
    return pack(s.width, false);
  }
  void layoutSubviews() override {
    UIView::layoutSubviews();
    pack(bounds().width(), true);
  }

private:
  NXKit::NXSize pack(NXKit::NXFloat width, bool apply) {
    NXKit::NXFloat x = 0, y = 0, row = 0;
    for (auto tag : tagViews) {
      auto size = tag->sizeThatFits({10000, 10000});
      size.width = std::min(width, size.width);
      if (x > 0 && x + size.width > width) {
        x = 0;
        y += row + marginY;
        row = 0;
      }
      if (apply) {
        tag->setFrame({x, y, size.width, size.height});
        tag->layer()->setCornerRadius(size.height / 2);
        tag->layer()->setCornerCurve(NXKit::CALayerCornerCurve::continuous);
        tag->setClipsToBounds(true);
      }
      x += size.width + marginX;
      row = std::max(row, size.height);
    }
    return {width, y + row};
  }
};
} // namespace ReManga
