# Magnum Car Demo Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a native macOS Magnum desktop demo that shows a centered 3D car model with a simple top/left/bottom HUD overlay.

**Architecture:** Start from a minimal Magnum `Sdl2Application`, prove the local build and render loop first, then layer in a simple 3D presentation scene, then add the ImGui HUD, and finally import a permissively licensed low-poly car model. Keep scene rendering and HUD rendering separated so the first version is fast to deliver and easy to extend.

**Tech Stack:** C++, CMake, Corrade, Magnum, magnum-plugins, magnum-integration, SDL2, OpenGL, glTF/GLB assets

---

## File Structure

- `CMakeLists.txt`: top-level build configuration, dependency wiring, target definition
- `README.md`: local setup, build, run, asset notes
- `src/main.cpp`: process entry point and application bootstrap
- `src/App.h`: application class declaration
- `src/App.cpp`: main loop, event handling, render sequencing
- `src/SceneRenderer.h`: 3D scene renderer declaration
- `src/SceneRenderer.cpp`: camera, lights, ground, model draw path
- `src/HudRenderer.h`: HUD renderer declaration
- `src/HudRenderer.cpp`: ImGui overlay layout and values
- `src/AssetLoader.h`: asset loading interface
- `src/AssetLoader.cpp`: GLB/glTF import and simple load error handling
- `assets/car/`: chosen car asset and related files

### Task 1: Bootstrap The Native Magnum App

**Files:**
- Create: `CMakeLists.txt`
- Create: `src/main.cpp`
- Create: `src/App.h`
- Create: `src/App.cpp`
- Create: `README.md`

- [ ] **Step 1: Create the top-level CMake target**

```cmake
cmake_minimum_required(VERSION 3.20)
project(MagnumCarDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Magnum REQUIRED Sdl2Application GL)

add_executable(magnum-car-demo
    src/main.cpp
    src/App.cpp
)

target_include_directories(magnum-car-demo PRIVATE src)
target_link_libraries(magnum-car-demo PRIVATE
    Magnum::Application
    Magnum::GL
)
```

- [ ] **Step 2: Create a minimal application shell**

```cpp
// src/App.h
#pragma once

#include <Magnum/Platform/Sdl2Application.h>

class App final: public Magnum::Platform::Application {
public:
    explicit App(const Arguments& arguments);

private:
    void drawEvent() override;
    void viewportEvent(ViewportEvent& event) override;
};
```

```cpp
// src/main.cpp
#include "App.h"

MAGNUM_APPLICATION_MAIN(App)
```

```cpp
// src/App.cpp
#include "App.h"

#include <Magnum/GL/DefaultFramebuffer.h>
#include <Magnum/GL/Renderer.h>

using namespace Magnum;

App::App(const Arguments& arguments): Platform::Application{
    arguments,
    Configuration{}.setTitle("Magnum Car Demo").setSize({1280, 720})
} {
    GL::Renderer::enable(GL::Renderer::Feature::DepthTest);
    GL::Renderer::enable(GL::Renderer::Feature::FaceCulling);
}

void App::drawEvent() {
    GL::defaultFramebuffer.clear(GL::FramebufferClear::Color|GL::FramebufferClear::Depth);
    swapBuffers();
    redraw();
}

void App::viewportEvent(ViewportEvent& event) {
    GL::defaultFramebuffer.setViewport({{}, event.framebufferSize()});
}
```

- [ ] **Step 3: Verify configure/build succeeds**

Run:

```bash
cmake -S . -B build
cmake --build build
```

Expected:

```text
Configuring done
Generating done
Built target magnum-car-demo
```

- [ ] **Step 4: Verify the app launches**

Run:

```bash
./build/magnum-car-demo
```

Expected:

```text
A window opens and stays responsive with a clear background.
```

- [ ] **Step 5: Commit**

```bash
git add CMakeLists.txt README.md src/main.cpp src/App.h src/App.cpp
git commit -m "feat: bootstrap Magnum desktop app"
```

### Task 2: Add The Basic 3D Presentation Scene

**Files:**
- Modify: `CMakeLists.txt`
- Modify: `src/App.h`
- Modify: `src/App.cpp`
- Create: `src/SceneRenderer.h`
- Create: `src/SceneRenderer.cpp`

- [ ] **Step 1: Add the rendering component to the build**

```cmake
find_package(Magnum REQUIRED Sdl2Application GL Shaders MeshTools Primitives Trade SceneGraph)

add_executable(magnum-car-demo
    src/main.cpp
    src/App.cpp
    src/SceneRenderer.cpp
)

target_link_libraries(magnum-car-demo PRIVATE
    Magnum::Application
    Magnum::GL
    Magnum::MeshTools
    Magnum::Primitives
    Magnum::SceneGraph
    Magnum::Shaders
    Magnum::Trade
)
```

- [ ] **Step 2: Add a focused scene renderer**

```cpp
// src/SceneRenderer.h
#pragma once

#include <Magnum/Math/Color.h>
#include <Magnum/Vector2.h>

class SceneRenderer {
public:
    void resize(const Magnum::Vector2i& framebufferSize);
    void draw();
};
```

```cpp
// src/SceneRenderer.cpp
#include "SceneRenderer.h"

#include <Magnum/GL/DefaultFramebuffer.h>

using namespace Magnum;

void SceneRenderer::resize(const Vector2i&) {}

void SceneRenderer::draw() {
    GL::defaultFramebuffer.clear(GL::FramebufferClear::Color|GL::FramebufferClear::Depth);
}
```

- [ ] **Step 3: Route 3D drawing through `App`**

```cpp
// App members
SceneRenderer _scene;
```

```cpp
// drawEvent()
_scene.draw();
swapBuffers();
redraw();
```

```cpp
// viewportEvent()
GL::defaultFramebuffer.setViewport({{}, event.framebufferSize()});
_scene.resize(event.framebufferSize());
```

- [ ] **Step 4: Add the first visible scene content**

Implementation target:

```text
Render a simple ground/base and a placeholder object in the center so camera, depth, and scene framing are proven before model import.
```

Run:

```bash
cmake --build build
./build/magnum-car-demo
```

Expected:

```text
The window shows a basic 3D presentation scene with a centered placeholder and visible depth.
```

- [ ] **Step 5: Commit**

```bash
git add CMakeLists.txt src/App.h src/App.cpp src/SceneRenderer.h src/SceneRenderer.cpp
git commit -m "feat: add basic 3D presentation scene"
```

### Task 3: Add The HUD Overlay

**Files:**
- Modify: `CMakeLists.txt`
- Modify: `src/App.h`
- Modify: `src/App.cpp`
- Create: `src/HudRenderer.h`
- Create: `src/HudRenderer.cpp`

- [ ] **Step 1: Add ImGui integration dependencies**

```cmake
find_package(MagnumIntegration REQUIRED ImGui)

add_executable(magnum-car-demo
    src/main.cpp
    src/App.cpp
    src/SceneRenderer.cpp
    src/HudRenderer.cpp
)

target_link_libraries(magnum-car-demo PRIVATE
    Magnum::Application
    Magnum::GL
    Magnum::MeshTools
    Magnum::Primitives
    Magnum::SceneGraph
    Magnum::Shaders
    Magnum::Trade
    MagnumIntegration::ImGui
)
```

- [ ] **Step 2: Create the HUD renderer**

```cpp
// src/HudRenderer.h
#pragma once

#include <Magnum/Vector2.h>

class HudRenderer {
public:
    void setup(const Magnum::Vector2i& windowSize, const Magnum::Vector2i& framebufferSize);
    void resize(const Magnum::Vector2i& windowSize, const Magnum::Vector2i& framebufferSize);
    void draw();
};
```

```text
The first implementation should render three simple ImGui regions:
- top status bar
- left status panel
- bottom speed display
```

- [ ] **Step 3: Initialize and call the HUD after 3D rendering**

```text
In `App`, initialize the HUD once, pass resize events through, and call `_hud.draw()` after `_scene.draw()` and before `swapBuffers()`.
```

- [ ] **Step 4: Verify the overlay layout**

Run:

```bash
cmake --build build
./build/magnum-car-demo
```

Expected:

```text
The 3D scene remains visible and the HUD appears in top, left, and bottom regions without covering the whole viewport.
```

- [ ] **Step 5: Commit**

```bash
git add CMakeLists.txt src/App.h src/App.cpp src/HudRenderer.h src/HudRenderer.cpp
git commit -m "feat: add HUD overlay"
```

### Task 4: Import And Display The Car Model

**Files:**
- Modify: `CMakeLists.txt`
- Create: `src/AssetLoader.h`
- Create: `src/AssetLoader.cpp`
- Modify: `src/SceneRenderer.h`
- Modify: `src/SceneRenderer.cpp`
- Create: `assets/car/`
- Modify: `README.md`

- [ ] **Step 1: Add import-related dependencies**

```cmake
find_package(Magnum REQUIRED
    Sdl2Application GL Shaders MeshTools Primitives Trade SceneGraph
    AnyImageImporter AnySceneImporter AnyImporter
)

add_executable(magnum-car-demo
    src/main.cpp
    src/App.cpp
    src/SceneRenderer.cpp
    src/HudRenderer.cpp
    src/AssetLoader.cpp
)
```

- [ ] **Step 2: Add a minimal asset loading interface**

```cpp
// src/AssetLoader.h
#pragma once

#include <string>

struct LoadResult {
    bool ok;
    std::string message;
};

class AssetLoader {
public:
    LoadResult loadCar(const std::string& path);
};
```

- [ ] **Step 3: Place a simple permissive car asset under `assets/car/`**

Expected asset properties:

```text
- free and permissive license
- preferably GLB
- low poly
- small enough for easy iteration
```

Document in `README.md`:

```text
- asset source
- license
- exact filename expected by the app
```

- [ ] **Step 4: Replace the placeholder center object with the imported car when available**

Implementation target:

```text
If the asset loads, draw the car centered in the scene.
If the asset fails to load, keep the app running and continue showing the placeholder scene plus HUD.
```

Run:

```bash
cmake --build build
./build/magnum-car-demo
```

Expected:

```text
The app opens with the car visible in the center, or logs a useful load failure while still opening the window.
```

- [ ] **Step 5: Commit**

```bash
git add CMakeLists.txt README.md src/AssetLoader.h src/AssetLoader.cpp src/SceneRenderer.h src/SceneRenderer.cpp assets/car
git commit -m "feat: load and render car model"
```

### Task 5: Final Polish And Verification

**Files:**
- Modify: `src/App.cpp`
- Modify: `src/SceneRenderer.cpp`
- Modify: `src/HudRenderer.cpp`
- Modify: `README.md`

- [ ] **Step 1: Tune the presentation**

Implementation target:

```text
Adjust camera framing, model scale, clear color, light intensity, and HUD spacing until the first-run experience clearly matches the approved concept.
```

- [ ] **Step 2: Verify resize and shutdown behavior**

Run:

```bash
./build/magnum-car-demo
```

Expected:

```text
The app resizes without obvious HUD breakage and closes cleanly.
```

- [ ] **Step 3: Finalize the run instructions**

`README.md` should include:

```text
- dependency expectations
- configure/build commands
- run command
- asset placement notes
- known first-version limitations
```

- [ ] **Step 4: Final verification**

Run:

```bash
cmake -S . -B build
cmake --build build
./build/magnum-car-demo
```

Expected:

```text
The demo launches as a native macOS app, shows the centered car model, and shows top/left/bottom HUD regions.
```

- [ ] **Step 5: Commit**

```bash
git add README.md src/App.cpp src/SceneRenderer.cpp src/HudRenderer.cpp
git commit -m "chore: finalize Magnum car demo"
```
