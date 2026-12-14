cmake_minimum_required(VERSION 3.20)
if(CMAKE_HOST_APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version")
endif()
project(LittleWorld VERSION 1.0.0 LANGUAGES C CXX)
if(APPLE)
    enable_language(OBJC OBJCXX)
endif()
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
if(MSVC)
 set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
FetchContent_Declare(raylib URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz)
FetchContent_MakeAvailable(raylib)
add_executable(LittleWorld src/main.cpp
 src/core/application.cpp
 src/system/keyboard_guard.cpp
 src/objects/catalog.cpp
 src/objects/art.cpp
 src/objects/object.cpp
 src/objects/motion.cpp
 src/world/landscape.cpp
 src/world/environment.cpp
 src/world/background.cpp
 src/world/atmosphere.cpp
 src/render/scene.cpp
 src/render/transition.cpp
 src/audio/engine.cpp
 src/audio/sounds.cpp
 src/audio/music.cpp
 src/audio/ambience.cpp
 src/audio/world_audio.cpp
    src/system/controls.cpp
    src/system/diagnostics.cpp)
target_include_directories(LittleWorld PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(LittleWorld PRIVATE raylib)
if(APPLE)
 target_sources(LittleWorld PRIVATE src/system/macos_presentation.mm)
 target_link_libraries(LittleWorld PRIVATE "-framework AppKit")
 target_sources(LittleWorld PRIVATE resources/LittleWorld.icns)
 set_source_files_properties(resources/LittleWorld.icns PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
 set_target_properties(LittleWorld PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/resources/Info.plist.in"
  MACOSX_BUNDLE_ICON_FILE "LittleWorld.icns"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
  MACOSX_BUNDLE_BUNDLE_VERSION "1"
  MACOSX_BUNDLE TRUE
  MACOSX_BUNDLE_BUNDLE_NAME "LittleWorld"
  MACOSX_BUNDLE_GUI_IDENTIFIER "local.ankikur.littleworld")
endif()
if(WIN32)
 enable_language(RC)
 target_sources(LittleWorld PRIVATE resources/LittleWorld.rc)
 target_include_directories(LittleWorld PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/resources")
 target_link_libraries(LittleWorld PRIVATE user32)
endif()
if(MSVC)
 target_link_options(LittleWorld PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
endif()
