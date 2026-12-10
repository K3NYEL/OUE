# OUE Engine — Native C++

This is the native C++ engine foundation. The original Python/Ursina implementation remains in the repository as a reference during migration; it is not linked into this executable.

## Stack

- C++20
- Raylib 5.5
- CMake 3.21+
- GLSL 330

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

Run the executable from its output directory so the adjacent `shaders/` folder is found.

## Modules

- `Renderer`: common flat-face directional diffuse shader for every assigned model material. There is no specular, metallic or environment-reflection term.
- `Scene`: named render objects, transforms, visibility and draw traversal.
- `AssetManager`: cached GLB/model and sound loading with explicit cleanup.
- `Input`: keyboard and mouse state wrapper.
- `GameStateController` / `WaveDirector`: high-level state transitions and intermission timing.
- `SaveSystem`: validated key/value profile storage using a temporary file before replacement.
- `Ui`: tactical menu, pause overlay and HUD primitives.

## Rendering behavior

The shader derives a geometric face normal from screen-space derivatives. This keeps low-poly facets visible even if the source model contains smoothed vertex normals. All materials use the same ambient-plus-directional diffuse equation. Material tint remains available.

## Current milestone and known boundaries

This branch is a native engine foundation and renderer testbed, not yet a complete gameplay-equivalent replacement of `game/engine.py`. It currently has no real-time shadow-map pass, full player controller, collision/physics world, enemy AI, complete shop/HUD behavior, weapon systems, or migration of the original save format. The existing Python game remains untouched. Those systems must be ported and validated in separate milestones before the C++ executable can replace the original game.
