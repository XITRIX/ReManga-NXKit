#pragma once
#include <UIKit.h>
namespace ReManga {
// Portable rendering of the reference's FluidGradient dependency. Public app
// call shape and original blob/highlight/speed/blur parameters are retained.
class UIFluidGradientView : public NXKit::UIViewController {
public:
  UIFluidGradientView(std::vector<NXKit::UIColor> blobs,
                      std::vector<NXKit::UIColor> highlights,
                      NXKit::NXFloat speed = 1, NXKit::NXFloat blur = .75);
};
} // namespace ReManga
