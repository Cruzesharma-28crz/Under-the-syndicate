# UNDER THE SYNDICATE

A custom C++ open-world action-adventure project targeting Windows, Linux and Android.

## Build
Requirements: CMake 3.16+ and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

Run the PACE demonstration as `build/uts_pace_demo` on Linux/macOS or `build/Release/uts_pace_demo.exe` with a Visual Studio generator on Windows.

## Current implementation
- PACE adaptive quality, render LOD and simulation-tier policies.
- Per-entity staggered simulation scheduling.
- CPU frustum/AABB visibility test.
- Distance-based chunk activation with a retention radius to reduce streaming churn.
- CMake build, automated tests and Windows/Linux/macOS CI.

This is an engine foundation, not yet a complete playable game. Renderer-side batching, texture atlases, baked lighting, GPU timing and shadow budgets are required future systems, not claims of completed functionality.

See `docs/development-roadmap.md`, `docs/performance-design.md`, and `assets/ASSET_SOURCES.md`.
