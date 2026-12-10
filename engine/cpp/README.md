# OUE Engine — Native C++

This directory is the first native C++ engine foundation. The existing Python/Ursina game remains intact while systems are migrated in stages.

## Stack

- C++20
- Raylib 5.5
- CMake 3.21+
- GLSL 330

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run the resulting `oue_engine` executable from the repository root or its build output directory after ensuring the `shaders/` directory is beside the executable.

## Rendering baseline

All models passed through `oue::Renderer::Apply(Model&)` receive the same global shader:

- one fixed directional light;
- a restrained ambient contribution;
- diffuse face lighting;
- no specular/reflection term;
- model normals preserved for a faceted low-poly appearance.

This first milestone is a renderer validation scene, not yet a replacement for the gameplay systems in `game/engine.py`. Shadow mapping, asset migration, gameplay, audio, UI, and save compatibility remain subsequent milestones.
