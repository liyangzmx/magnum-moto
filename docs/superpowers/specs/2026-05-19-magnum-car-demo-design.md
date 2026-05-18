# Magnum Car Demo Design

Date: 2026-05-19

## Overview

Build a native macOS desktop demo based on Magnum using C++, CMake, `Magnum::Platform::Sdl2Application`, OpenGL rendering, a centered 3D car model, and a simple 2D HUD around the edges of the window.

This first version is intentionally optimized for fastest time to a working result instead of polish. The goal is to prove out the local build, rendering stack, asset loading path, and HUD overlay architecture in a clean, minimal demo.

## Goals

- Run locally on macOS as a native desktop app.
- Use C++ + CMake + Magnum + SDL2Application + OpenGL as the base stack.
- Display a 3D car model in the center of the scene.
- Display a simple 2D HUD:
  - top status bar
  - left status panel
  - bottom speed display
- Keep the project structure clean enough to extend later.

## Non-Goals

- Cross-platform support beyond macOS for the first version.
- High-fidelity automotive UI styling.
- Driving physics, input simulation, or vehicle gameplay.
- A full environment such as roads, buildings, or traffic.
- Advanced materials or custom render pipelines.

## Recommended Approach

Use a single-window Magnum desktop application with two rendering passes per frame:

1. Render the 3D scene containing the car, camera, lights, and a simple ground or presentation base.
2. Render the HUD as an ImGui overlay using Magnum Integration.

This is the recommended approach because it produces a working demo fastest while keeping the 3D rendering path and the 2D overlay path clearly separated.

## Alternatives Considered

### Option A: Magnum + ImGui HUD

Recommended.

Pros:

- Fastest path to visible results.
- HUD panels map naturally to ImGui windows.
- Lower risk for text rendering and layout.
- Keeps focus on local build success and model import.

Cons:

- Visual style is more utilitarian than product-polished.
- HUD will look like an engineering demo in the first version.

### Option B: Magnum + Custom 2D HUD Rendering

Pros:

- More control over appearance.
- Better foundation for a product-like automotive UI.

Cons:

- Slower to build.
- More work for text, panel shapes, layout, and styling.
- Higher risk for first-pass delivery.

### Option C: Build a deeper engine-style architecture first

Pros:

- Cleaner long-term abstractions from day one.

Cons:

- Delays visible results.
- Premature complexity for an empty project.

## User Experience

When the application launches, the user sees a single window with:

- a top status bar showing labels such as readiness and FPS
- a left-side panel with simple vehicle-state placeholders such as gear, mode, and steering state
- a bottom-center speed readout
- a large center viewport containing a car model on a simple presentation surface

The first version does not need rich interaction. Static HUD values or lightly changing demo values are acceptable.

## Architecture

### Application Shell

Responsibility:

- own the Magnum `Sdl2Application`
- initialize OpenGL state
- initialize scene and HUD subsystems
- drive the render loop
- process window and basic input events

### Scene Renderer

Responsibility:

- manage the 3D scene
- set up camera and transforms
- configure simple lighting
- draw the car model
- draw a minimal ground plane or platform

Expected first-pass scene characteristics:

- one centered car
- one or two basic lights
- one simple background or clear color
- one simple base plane or presentation stand

### HUD Renderer

Responsibility:

- initialize ImGui integration
- render top, left, and bottom HUD regions
- display placeholder or demo values
- remain independent from model loading logic

HUD layout:

- top bar: status / title / FPS
- left panel: gear / mode / steering or similar values
- bottom bar: large speed value

### Asset Loader

Responsibility:

- load the selected car model
- manage model resource paths
- handle simple failure reporting if the asset cannot be loaded

Preferred asset format:

- `GLB` first
- `glTF` acceptable if texture/resource layout is simple

## Project Structure

Suggested initial structure:

```text
.
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── App.h
│   ├── App.cpp
│   ├── SceneRenderer.h
│   ├── SceneRenderer.cpp
│   ├── HudRenderer.h
│   ├── HudRenderer.cpp
│   ├── AssetLoader.h
│   └── AssetLoader.cpp
├── assets/
│   └── car/
├── docs/
│   └── superpowers/
│       └── specs/
└── README.md
```

Exact filenames can change during implementation if a simpler layout proves more practical, but responsibilities should remain separated.

## Dependencies

Core dependencies:

- Corrade
- Magnum
- magnum-plugins
- magnum-integration
- SDL2

Magnum capabilities needed:

- `Sdl2Application`
- OpenGL rendering
- `GltfImporter`
- ImGui integration

## Asset Plan

The first-pass car model should come from a simple, free, low-poly asset source with a permissive license and easy import path.

Preferred source:

- Kenney `Car Kit` under CC0

Selection criteria:

- low complexity
- likely to import cleanly
- ideally distributed as a single `GLB`
- minimal or no texture dependency complexity

If the chosen public asset has import issues, the fallback is to use another simple CC0 or similarly permissive low-poly car in `GLB` format.

## Build Strategy

Use Magnum's official CMake integration approach and reuse established bootstrap patterns where practical.

Recommended sequencing:

1. Create the minimal application shell.
2. Verify local configure/build/run with an empty or clear-color window.
3. Add a minimal 3D scene and confirm rendering works.
4. Add ImGui HUD overlay.
5. Add car model loading.
6. Tune layout, transforms, and presentation.

This sequence minimizes debugging scope at each step.

## Error Handling

The first version only needs lightweight error handling:

- fail clearly if required dependencies are missing
- print useful messages if the model cannot be loaded
- allow the app to run with a fallback empty scene where reasonable

If model loading fails, the preferred behavior is:

- keep the window opening if possible
- show the HUD
- log the model-load failure

## Testing And Validation

Validation for the first version is primarily runtime-based:

- project configures on macOS
- project builds successfully
- app launches without immediate crash
- 3D viewport renders
- car model is visible
- HUD panels appear in correct regions
- app closes normally

Useful follow-up checks:

- verify asset paths work from the documented run location
- verify window resizing does not break HUD layout

## Risks

### Dependency Risk

The biggest risk is the local dependency chain for Corrade, Magnum, plugins, integration, and SDL2.

Mitigation:

- prove the window and basic rendering first
- avoid mixing too many moving parts in the first build step

### Asset Import Risk

The selected model may have awkward transforms, missing textures, or importer edge cases.

Mitigation:

- prefer simple low-poly `GLB`
- test import with the simplest candidate first

### HUD Complexity Risk

Custom-styled HUD work could slow down delivery significantly.

Mitigation:

- use ImGui first
- defer stylization to later iterations

## Acceptance Criteria

The design is considered successfully implemented when:

- a native macOS app can be configured, built, and run locally
- the app uses Magnum with `Sdl2Application`
- a 3D car model is visible in the center of the scene
- a top HUD bar is visible
- a left HUD panel is visible
- a bottom speed display is visible
- the project has enough structure to support later iteration

## Open Implementation Decisions Already Resolved

- Platform target: macOS only for the first version
- Technology stack: C++ + CMake + Magnum + SDL2Application + OpenGL
- Delivery style: fastest path to working result
- HUD implementation: ImGui overlay is acceptable
- Car model source direction: use a free externally sourced car model

## Implementation Readiness

This project is ready for implementation planning.

The next step is to turn this design into a concrete execution plan with ordered build, integration, asset, and validation tasks.
