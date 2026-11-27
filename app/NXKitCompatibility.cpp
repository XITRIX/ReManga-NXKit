#include <UIApplicationDelegate.h>

// NXKit 1e613eb3 declares this non-pure virtual hook without defining it in
// UIKitCore; the Demo supplies its definition as application code. Preserve
// that link contract here so a normal App subclass can override the hook.
// Remove this adapter when UIKitCore supplies its own default implementation.
namespace NXKit {
bool UIApplicationDelegate::applicationDidFinishLaunchingWithOptions(
    UIApplication *, std::map<std::string, std::any>) {
  return true;
}
} // namespace NXKit
