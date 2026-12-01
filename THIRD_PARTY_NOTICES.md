# Dependencies and reference assets

* NXKit: pinned Git submodule, https://github.com/XITRIX/NXKit. See its license and
  nested dependency licenses. Only UIKitCore and the Apple-styled UIKit module link.
* nlohmann/json 3.11.3: ThirdParty/json/json.hpp, MIT license (full notice in header).
  Source: https://github.com/nlohmann/json/releases/tag/v3.11.3.
* libcurl: Switch HTTP/TLS transport supplied by devkitPro; see the curl license.
* Switch 2 build: [libounce and OunceVK](https://github.com/ouncebrew/ounce-devkit)
  supply the Switch 2 runtime and Vulkan driver. Their notices accompany the SDK packages.
* Inter 4.0: The Inter Project Authors, SIL Open Font License 1.1.
  The font files and license are embedded in the Switch 2 NRO.
  Source: https://github.com/rsms/inter/releases/tag/v4.0.
* Switch WebP decoding uses the libwebp revision pinned by Skia. The license and
  patent grant are included in app/platforms/switch2/romfs/libwebp-LICENSE.txt.
* Switch 2 HTTPS trust bundle: Mozilla CA certificates from 5 November 2026,
  in PEM format from https://curl.se/docs/caextract.html.
* Native ReManga reference: local source revision 720f8e9. The app icon and provider
  logos are reused from the user's reference application; Swift code is not linked.
  C++ application code translates the reference source. Fallback line icons are authored app-local SVGs.
* API test fixtures contain public Re:Manga metadata captured 16 November 2026.
  Manga artwork and chapter content remain remote, owned by their respective owners;
  downloaded content is stored in the user's private application cache.

* MvvmFoundation: source-shaped C++ translation of the user's MIT-licensed dependency; see Libraries/MvvmFoundation/LICENSE. The Image and collection/binding helper names follow that dependency.
* jathu/UIImageColors: algorithm port, MIT; see Libraries/UIImageColors/LICENSE and attribution in UIImageColors.cpp.
* Cindori/FluidGradient: portable rendering port, MIT; see Libraries/FluidGradient/LICENSE.
* TagListView's call shape/packing behavior is reproduced with measured portable views; the app's source cell parameters are retained. This is a scenario port, not a complete distribution of that Swift dependency.
