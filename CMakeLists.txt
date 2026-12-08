cmake_minimum_required(VERSION 3.16)
project(FoxGameLibrary VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    SDL3
    URL https://github.com/libsdl-org/SDL/archive/refs/tags/release-3.4.22.zip
    URL_HASH SHA256=A0339081F0BEA3E31FCE2A46C2D1750BC00C5298DD8F4681AB19E3F39A2A3449
)
FetchContent_MakeAvailable(SDL3)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Concurrent Svg Network)

add_library(GameControllerSupport STATIC
    "src/utils/controller/controllerSupport.h"
    "src/utils/controller/controllerSupport.cpp"
)

target_include_directories(GameControllerSupport PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(GameControllerSupport PUBLIC
    Qt6::Widgets
    SDL3::SDL3-static
)

target_compile_definitions(GameControllerSupport PRIVATE SDL_MAIN_HANDLED)

qt_add_executable(FoxGameLibrary
    "src/main.cpp"
    "src/ui/mainWindow.h"
    "src/ui/mainWindow.cpp"
    "src/ui/darkTheme.cpp"
    "src/ui/lightTheme.cpp"
    "src/ui/themeManager.cpp"
    "src/ui/menubar.cpp"
    "src/ui/toolbar.cpp"
    "src/ui/settings.cpp"
    "src/ui/gameProfile.cpp"
    "src/ui/createLibraryPage.cpp"
    "src/ui/createGameCard.cpp"
    "src/ui/toggleTheme.h"
    "src/ui/gameScanner.h"
    "src/ui/messageBox.h"
)

set_target_properties(FoxGameLibrary PROPERTIES
    OUTPUT_NAME "FOX Game Library"
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

target_link_libraries(FoxGameLibrary PRIVATE 
    Qt6::Core 
    Qt6::Widgets 
    Qt6::Concurrent
    Qt6::Svg
    GameControllerSupport
)

add_custom_command(TARGET FoxGameLibrary POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/app"
        "$<TARGET_FILE_DIR:FoxGameLibrary>/assets/app"
)

qt_add_executable(Uninstaller
    "src/uninstaller_main.cpp"
)

set_target_properties(Uninstaller PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE FALSE
)

target_link_libraries(Uninstaller PRIVATE 
    Qt6::Core 
    Qt6::Widgets
    GameControllerSupport
)

qt_add_executable(Updater
    "src/updater_main.cpp"
)

target_compile_definitions(Updater PRIVATE APP_VERSION="${PROJECT_VERSION}")

set_target_properties(Updater PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE FALSE
)

target_link_libraries(Updater PRIVATE 
    Qt6::Core 
    Qt6::Widgets
    Qt6::Network
    GameControllerSupport
)

include(GNUInstallDirs)

install(TARGETS
    FoxGameLibrary
    Uninstaller
    Updater
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)

install(FILES
    "THIRD_PARTY_NOTICES.txt"
    "LICENSES/LGPL-3.0.txt"
    "LICENSES/GPL-3.0.txt"
    "LICENSES/Qt-LGPL.txt"
    "LICENSES/SDL3.txt"
    DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/licenses/FoxGameLibrary"
)

if(APPLE)
    set(APP_ASSET_INSTALL_DIR
        "${CMAKE_INSTALL_BINDIR}/FOX Game Library.app/Contents/MacOS/assets")
else()
    set(APP_ASSET_INSTALL_DIR "${CMAKE_INSTALL_BINDIR}/assets")
endif()

install(DIRECTORY "assets/app"
    DESTINATION "${APP_ASSET_INSTALL_DIR}"
)

qt_generate_deploy_app_script(
    TARGET FoxGameLibrary
    OUTPUT_SCRIPT deploy_script_FoxGameLibrary
    NO_UNSUPPORTED_PLATFORM_ERROR
)
qt_generate_deploy_app_script(
    TARGET Uninstaller
    OUTPUT_SCRIPT deploy_script_Uninstaller
    NO_UNSUPPORTED_PLATFORM_ERROR
)
qt_generate_deploy_app_script(
    TARGET Updater
    OUTPUT_SCRIPT deploy_script_Updater
    NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT "${deploy_script_FoxGameLibrary}")
install(SCRIPT "${deploy_script_Uninstaller}")
install(SCRIPT "${deploy_script_Updater}")
