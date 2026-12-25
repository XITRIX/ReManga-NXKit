cmake_minimum_required(VERSION 3.29)

option(REMANGA_MODEL_TESTS_ONLY "Build portable model tests without a GPU SDK" OFF)
if(REMANGA_MODEL_TESTS_ONLY)
    project(ReMangaModelTests LANGUAGES CXX)
    set(CMAKE_CXX_STANDARD 20)
    enable_testing()
    add_executable(ReMangaModelTests tests/ModelTests.cpp app/model/Models.cpp app/services/Http.cpp)
    target_include_directories(ReMangaModelTests PRIVATE app ReManga ThirdParty/json)
    target_compile_definitions(ReMangaModelTests PRIVATE FIXTURE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures")
    add_test(NAME ReMangaModelTests COMMAND ReMangaModelTests)
    return()
endif()

set(UIKIT_PATH "${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/NXKit")
include("${UIKIT_PATH}/Submodules/cmake/toolchain.cmake")
project(ReManga LANGUAGES C CXX)
if(PLATFORM_SWITCH AND NOT PLATFORM_SWITCH2)
    set(PKG_CONFIG_EXECUTABLE "$ENV{DEVKITPRO}/portlibs/switch/bin/aarch64-none-elf-pkg-config" CACHE FILEPATH "Switch pkg-config")
endif()
if(APPLE)
    enable_language(OBJC OBJCXX)
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OBJCXX_STANDARD 20)
set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)
set(VERSION_MAJOR 0)
set(VERSION_MINOR 1)
set(VERSION_ALTER 0)
set(VERSION_BUILD 1)
set(PACKAGE_NAME "ru.xitrix.remanga.nxkit")
set(PROJECT_AUTHOR "XITRIX")
set(PROJECT_TITLEID "0100000000001001")
set(PROJECT_ICON "${CMAKE_CURRENT_SOURCE_DIR}/resources/icon.jpg")
if(PLATFORM_SWITCH)
    set(PROJECT_ICON "${CMAKE_CURRENT_SOURCE_DIR}/resources/switch-icon.jpg")
endif()
set(PROJECT_RESOURCES "${CMAKE_CURRENT_SOURCE_DIR}/resources")
if(PLATFORM_SWITCH2)
    set(PROJECT_NRO_ROMFS "${CMAKE_CURRENT_SOURCE_DIR}/app/platforms/switch2/romfs")
endif()
set(UIKIT_BUILD_UIKIT ON CACHE BOOL "Use Apple-styled components" FORCE)
set(UIKIT_BUILD_NXKIT OFF CACHE BOOL "Exclude Nintendo-styled components" FORCE)
set(UIKIT_BUILD_TESTS OFF CACHE BOOL "Build application separately" FORCE)
set(NXKIT_BUILD_TESTS OFF CACHE BOOL "Build application separately" FORCE)
add_libromfs(ReManga "${PROJECT_RESOURCES}")
add_executable(ReManga app/main.cpp app/App.cpp app/NXKitCompatibility.cpp app/model/Models.cpp
    app/services/Services.cpp app/services/Http.cpp app/ui/Screens.cpp)
target_sources(ReManga PRIVATE
    ReManga/Core/SceneDelegate.cpp
    ReManga/Screens/Overlays/MangaPayment/MangaPaymentViewController.cpp
    ReManga/Screens/MangaReaderComments/MangaReaderCommentsViewModel.cpp
    ReManga/Screens/MangaReaderComments/MangaReaderCommentsViewController.cpp
    ReManga/Screens/Downloads/Cells/DownloadsMangaCell/ListViewMangaCell.cpp
    ReManga/Screens/Downloads/DownloadsViewModel.cpp
    ReManga/Screens/Downloads/DownloadsViewController.cpp
    ReManga/Screens/History/HistoryViewModel.cpp
    ReManga/Screens/History/HistoryViewController.cpp
    ReManga/Screens/CatalogFilters/CatalogFiltersViewModel.cpp
    ReManga/Screens/CatalogFilters/CatalogFiltersViewController.cpp
    ReManga/Screens/CatalogFilters/Cells/CatalogFilterHeaderCell/CatalogFilterHeaderCell.cpp
    ReManga/Screens/CatalogFilters/Cells/CatalogFilterItemCell/CatalogFilterItemCell.cpp
    ReManga/Screens/Profile/ProfileViewModel.cpp
    ReManga/Screens/Profile/ProfileViewController.cpp
    ReManga/Screens/Profile/Cells/ProfileActiveBackendCell/ProfileActiveBackendCell.cpp
    ReManga/Screens/Profile/Cells/ProfileAccountCell/ProfileAccountCell.cpp
    ReManga/Screens/Profile/Cells/ProfileUserAccountCell/ProfileUserAccountCell.cpp
    ReManga/Screens/Profile/Cells/ProfileColorPickerCell/ProfileColorPickerCell.cpp
    ReManga/Screens/ProfileDetails/ProfileDetailsViewController.cpp
    ReManga/Screens/ProfileDetails/ProfileDetailsViewModel.cpp
    ReManga/Screens/ProfileDetails/Cells/ProfileDetailsButtonCell/ProfileDetailsButtonCell.cpp
    ReManga/Screens/Bookmarks/BookmarksViewController.cpp
    ReManga/Screens/Bookmarks/BookmarksViewModel.cpp
    ReManga/Utils/Views/RoundProgress/AnimatedCircle.cpp
    ReManga/Utils/Views/RoundProgress/RoundedProgress.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsInsetCell/MangaDetailsInsetCell.cpp
    ReManga/Screens/MangaDetails/Cells/DetailsHeaderCap/DetailsHeaderCap.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsSelectorCell/MangaDetailsSelectorCell.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsDescriptionTextCell/MangaDetailsDescriptionTextCell.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsHeaderCell/MangaDetailsHeaderCell.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsLoadingPlaceholderCell/MangaDetailsLoadingPlaceholderCell.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsChapterCell/MangaDetailsChapterCell.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsChaptersMenuCell/MangaDetailsChaptersMenuCell.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsTagsCell/MangaDetailsTagsCell.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsTranslatorCell/MangaDetailsTranslatorCell.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsTitleSimilarsCell/MangaDetailsTitleSimilarsCell.cpp
    ReManga/Screens/MangaDetails/MangaDetailsViewModel.cpp
    ReManga/Screens/MangaDetails/Thin/MangaDetailsViewController_Thin.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsMakeCommentCell/MangaDetailsMakeCommentCell.cpp
    ReManga/Screens/MangaDetails/Cells/MangaDetailsCommentCell/MangaDetailsCommentCell.cpp
    ReManga/Screens/MangaReader/MangaReaderViewController.cpp
    ReManga/Screens/MangaReader/MangaReaderViewModel.cpp
    ReManga/Screens/MangaReader/Cells/MangaReaderPageCell/MangaReaderPageCell.cpp
    ReManga/Screens/MangaReader/Cells/MangaReaderLoadNextCell/MangaReaderLoadNextCell.cpp
    ReManga/Screens/DownloadDetails/DownloadDetailsViewModel.cpp
    ReManga/Screens/DownloadDetails/DownloadDetailsViewController.cpp
    ReManga/Screens/DownloadDetails/Cells/DownloadDetailsChapterCell/DownloadDetailsChapterCell.cpp
    ReManga/Utils/Views/UIFluidGradientView.cpp
    Libraries/UIImageColors/UIImageColors.cpp
    ReManga/Api/ReManga/ReMangaApi.cpp
    ReManga/Api/ReManga/Auth/ReMangaApi+Auth.cpp
    ReManga/Screens/Catalog/CatalogViewModel.cpp
    ReManga/Screens/Catalog/CatalogViewController.cpp
    ReManga/Screens/Catalog/Cells/MangaCell/MangaCell.cpp
    ReManga/Screens/Overlays/Loading/LoadingViewController.cpp
    ReManga/Screens/Overlays/Error/ErrorViewController.cpp)
target_include_directories(ReManga PRIVATE ReManga Libraries Libraries/MvvmFoundation Libraries/UIImageColors app ThirdParty/json)
if(PLATFORM_SWITCH2)
    target_sources(ReManga PRIVATE app/platforms/switch2/Typography.cpp
        app/platforms/switch2/ShaderBakeRequest.cpp app/ui/ShaderBake.cpp)
endif()
if(PLATFORM_IOS)
    # Avoid discovering the development Mac's libusb through host pkg-config.
    # SDL's native GameController backend remains available on iPhone/iPad.
    set(SDL_HIDAPI_LIBUSB OFF CACHE BOOL "No host USB driver in an iOS app" FORCE)
endif()
setup_project()
target_link_libraries(ReManga Xitrix::UIKit)

if(PLATFORM_SWITCH2)
    file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/generated/ReMangaShaderABI.hpp"
        CONTENT "#pragma once\n#define REMANGA_SWITCH_SHADER_ABI \"${NXKIT_SWITCH_SHADER_ABI}\"\n")
    target_include_directories(ReManga PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
    set(shader_tool "${NXKIT_HOST_PYTHON}" "${UIKIT_PATH}/scripts/switch/shared_shader_bake.py"
        --build-dir "${CMAKE_CURRENT_BINARY_DIR}" --cmake "${CMAKE_COMMAND}" --app-target ReManga
        "--address=${NXKIT_SWITCH_ADDRESS}" "--ftp-port=${NXKIT_SWITCH_FTP_PORT}"
        "--sd-root=${NXKIT_SWITCH_SD_ROOT}")
    add_custom_target(ReManga.switch-shaders
        COMMAND ${shader_tool} bundle USES_TERMINAL VERBATIM)
    add_custom_target(ReManga.switch-shader-verify
        COMMAND ${shader_tool} verify USES_TERMINAL VERBATIM)
endif()

if(APPLE)
    enable_language(OBJCXX)
    target_sources(ReManga PRIVATE app/platforms/apple/Http.mm app/platforms/apple/AccountToken.mm)
    set_source_files_properties(app/platforms/apple/Http.mm app/platforms/apple/AccountToken.mm
        PROPERTIES COMPILE_FLAGS "-fobjc-arc")
    target_link_libraries(ReManga "-framework Security")
else()
    target_sources(ReManga PRIVATE app/services/HttpCurl.cpp)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(CURL REQUIRED IMPORTED_TARGET libcurl)
    target_link_libraries(ReManga PkgConfig::CURL)
endif()

if(APPLE)
    set_target_properties(ReManga PROPERTIES XCODE_GENERATE_SCHEME TRUE
        XCODE_ATTRIBUTE_INFOPLIST_KEY_LSApplicationCategoryType "public.app-category.books"
        XCODE_ATTRIBUTE_INFOPLIST_KEY_GCRequiresControllerUserInteraction NO
        XCODE_ATTRIBUTE_INFOPLIST_KEY_GCSupportsGameMode NO)
    set(REMANGA_METAL_CACHE AUTO CACHE STRING "Embed NXKit Metal shaders (AUTO, ON, or OFF)")
    set_property(CACHE REMANGA_METAL_CACHE PROPERTY STRINGS AUTO ON OFF)
    set(remanga_shader_catalog "${UIKIT_PATH}/shaders/apple/catalog")
    set(remanga_metal_sdk iphonesimulator)
    set(remanga_metal_tools metallib)
    if(PLATFORM_IOS AND NOT CMAKE_OSX_SYSROOT MATCHES "[Ss]imulator")
        set(remanga_shader_catalog "${CMAKE_CURRENT_SOURCE_DIR}/app/platforms/ios/Metal")
        set(remanga_metal_sdk iphoneos)
        list(APPEND remanga_metal_tools metal-tt)
    endif()
    set(remanga_embed_metal "${REMANGA_METAL_CACHE}")
    if(REMANGA_METAL_CACHE STREQUAL "AUTO")
        set(remanga_embed_metal OFF)
        if(PLATFORM_IOS)
            set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${remanga_shader_catalog}/manifest.json")
            get_target_property(remanga_shader_abi UIKitCore NXKIT_METAL_SHADER_ABI)
            file(READ "${remanga_shader_catalog}/manifest.json" remanga_shader_manifest)
            string(JSON remanga_catalog_abi GET "${remanga_shader_manifest}" abi)
            if(remanga_shader_abi STREQUAL remanga_catalog_abi)
                set(remanga_embed_metal ON)
                foreach(tool IN LISTS remanga_metal_tools)
                    execute_process(COMMAND xcrun -sdk ${remanga_metal_sdk} --find ${tool}
                        RESULT_VARIABLE tool_result OUTPUT_QUIET ERROR_QUIET)
                    if(NOT tool_result EQUAL 0)
                        set(remanga_embed_metal OFF)
                    endif()
                endforeach()
            endif()
        endif()
    endif()
    if(remanga_embed_metal)
        include("${UIKIT_PATH}/cmake/NXKitMetalCache.cmake")
        nxkit_target_metal_shaders(ReManga "${remanga_shader_catalog}")
    endif()
endif()

# Ninja has no Xcode resource phases; build a valid simulator bundle explicitly.
if(PLATFORM_IOS AND PLATFORM MATCHES "^SIMULATOR" AND NOT CMAKE_GENERATOR STREQUAL "Xcode")
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    file(GLOB_RECURSE simulator_bundle_inputs CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/app/platforms/ios/*")
    set_property(TARGET ReManga APPEND PROPERTY LINK_DEPENDS
        ${simulator_bundle_inputs} "${CMAKE_CURRENT_SOURCE_DIR}/scripts/package_simulator.py")
    add_custom_command(TARGET ReManga POST_BUILD
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/scripts/package_simulator.py"
            --bundle "$<TARGET_BUNDLE_DIR:ReManga>"
            --resources "${CMAKE_CURRENT_SOURCE_DIR}/app/platforms/ios"
        VERBATIM)
endif()

# Uses the real services, view model and main queue with isolated token storage.
if(APPLE AND PLATFORM_DESKTOP)
    add_executable(CatalogStartupTests EXCLUDE_FROM_ALL
        tests/CatalogStartupTests.cpp app/NXKitCompatibility.cpp
        app/services/Services.cpp app/services/Http.cpp app/model/Models.cpp
        Libraries/UIImageColors/UIImageColors.cpp ReManga/Api/ReManga/ReMangaApi.cpp
        ReManga/Screens/Catalog/CatalogViewModel.cpp)
    target_include_directories(CatalogStartupTests PRIVATE
        ReManga Libraries Libraries/MvvmFoundation Libraries/UIImageColors app ThirdParty/json)
    target_link_libraries(CatalogStartupTests PRIVATE Xitrix::UIKit)
endif()

option(REMANGA_SWIPE_COMPARISON "Enable the isolated list swipe capture scene" OFF)
if(REMANGA_SWIPE_COMPARISON)
    set_property(SOURCE app/App.cpp app/ui/Screens.cpp APPEND PROPERTY
        COMPILE_DEFINITIONS REMANGA_SWIPE_COMPARISON)
    set_property(SOURCE app/App.cpp APPEND PROPERTY
        INCLUDE_DIRECTORIES "${UIKIT_PATH}/Demo/SwipeComparison")
endif()
