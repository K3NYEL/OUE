# OUE Engine — Native C++

This directory is the first native C++ engine foundation. The existing Python/Ursina game remains intact while systems are migrated in stages.

## Stack

- C++20
- Raylib 5.5
- CMake 3.21+
- GLSL 330

## Build

From the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run the executable with its output directory as the working directory so its adjacent `shaders/` folder is found. For a single-configuration Linux build:

```bash
cd build
./oue_engine
```

## Rendering baseline

All models passed through `oue::Renderer::Apply(Model&)` receive the same global shader:

- one fixed directional light;
- restrained ambient illumination;
- derivative-based flat face normals, preserving a faceted low-poly appearance;
- diffuse lighting only;
- no specular highlights, metallic response, or environment reflections;
- per-object tint remains supported.

This first milestone is a renderer validation scene, not yet a replacement for the gameplay systems in `game/engine.py`. Real-time shadow mapping, asset migration, gameplay, audio, UI, and save compatibility remain subsequent milestones.
