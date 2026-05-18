cmake_minimum_required(VERSION 3.20)

project(MagnumCarDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MODULE_PATH
    "${PROJECT_SOURCE_DIR}/third_party/magnum/modules/"
    "${PROJECT_SOURCE_DIR}/third_party/magnum-integration/modules/"
    ${CMAKE_MODULE_PATH})

option(MAGNUM_CAR_DEMO_ENABLE_IMGUI "Build with Magnum ImGui integration" ON)

add_subdirectory(third_party/corrade EXCLUDE_FROM_ALL)

set(MAGNUM_WITH_ANYIMAGEIMPORTER ON CACHE BOOL "" FORCE)
set(MAGNUM_WITH_ANYSCENEIMPORTER ON CACHE BOOL "" FORCE)
set(MAGNUM_WITH_SDL2APPLICATION ON CACHE BOOL "" FORCE)
add_subdirectory(third_party/magnum EXCLUDE_FROM_ALL)

if(MAGNUM_CAR_DEMO_ENABLE_IMGUI)
    set(IMGUI_DIR ${PROJECT_SOURCE_DIR}/third_party/imgui)
    set(MAGNUM_WITH_IMGUIINTEGRATION ON CACHE BOOL "" FORCE)
    add_subdirectory(third_party/magnum-integration EXCLUDE_FROM_ALL)
endif()

set(MAGNUM_BUILD_PLUGINS_STATIC ON CACHE BOOL "" FORCE)
set(MAGNUM_WITH_GLTFIMPORTER ON CACHE BOOL "" FORCE)
set(MAGNUM_WITH_STBIMAGEIMPORTER ON CACHE BOOL "" FORCE)
add_subdirectory(third_party/magnum-plugins EXCLUDE_FROM_ALL)

find_package(Magnum REQUIRED GL MeshTools Primitives SceneTools Shaders Sdl2Application Trade AnyImageImporter AnySceneImporter)

add_executable(magnum-car-demo
    src/main.cpp
    src/App.cpp
    src/AssetLoader.cpp
    src/SceneRenderer.cpp
    src/HudRenderer.cpp
)

target_include_directories(magnum-car-demo PRIVATE src)

target_link_libraries(magnum-car-demo PRIVATE
    Magnum::Application
    Magnum::GL
    Magnum::Magnum
    Magnum::MeshTools
    Magnum::Primitives
    Magnum::SceneTools
    Magnum::Shaders
    Magnum::Trade
    Magnum::AnyImageImporter
    Magnum::AnySceneImporter
    MagnumPlugins::GltfImporter
    MagnumPlugins::StbImageImporter
)

if(MAGNUM_CAR_DEMO_ENABLE_IMGUI)
    target_compile_definitions(magnum-car-demo PRIVATE MAGNUM_CAR_DEMO_ENABLE_IMGUI=1)
    target_link_libraries(magnum-car-demo PRIVATE MagnumIntegration::ImGui)
endif()
