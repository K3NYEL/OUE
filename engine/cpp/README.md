# OUE Engine — Native C++

Native C++20 engine foundation using Raylib 5.5, CMake and GLSL 330. The original Python/Ursina implementation remains untouched as a reference during the migration.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

Run the executable from its output directory so its adjacent `shaders/` directory is found.

## Architecture

The engine is organized by responsibility under `include/oue/` and `src/`:

- `core/`: application-independent state and input abstractions.
- `gameplay/`: player and gameplay controllers.
- `rendering/`: camera-facing rendering orchestration and material shader setup.
- `resources/`: model/audio asset loading and persistent profile data.
- `ui/`: menus, pause overlay, HUD and UI theme.
- `world/`: scene objects, scene traversal and collision primitives.
- `shaders/`: GLSL programs used by the renderer.
- `tests/`: automated core behavior tests.

Headers mirror the source directory layout. Keep public interfaces in `include/oue/<module>/` and implementations in `src/<module>/`. The executable entry point stays in `src/main.cpp`.

## Modules

- Renderer: one flat-face ambient + directional diffuse shader applied to every material; no specular, metallic or environment reflection.
- Scene: named render objects, transforms, visibility and draw traversal.
- AssetManager: cached GLB/model and sound loading with explicit cleanup.
- Input: keyboard and mouse state wrapper.
- CollisionWorld: static AABB collision and axis-separated movement resolution.
- PlayerController: first-person mouse look, WASD movement, sprint, jump and collision.
- GameStateController / WaveDirector: high-level state transitions and intermission timing.
- SaveSystem: key/value profile persistence with temporary-file replacement.
- Ui: tactical menu, pause overlay and HUD primitives.

## Lighting

The fragment shader derives a geometric face normal from screen-space derivatives, retaining visible low-poly facets even when source vertex normals are smoothed. Every material receives the same ambient-plus-directional diffuse model. There is deliberately no specular reflection term.

## Migration status

This branch is a native engine foundation and interactive renderer prototype. It is not yet a feature-equivalent replacement for `game/engine.py`. Real-time shadow mapping, complete scene/asset conversion, enemy behavior, the original shop and HUD, full game progression, and compatibility with existing save data remain open work. Do not remove the Ursina implementation until those areas have been ported and validated.
