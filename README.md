# UNDER THE SYNDICATE

A custom C++17 game runtime and story-driven urban action-adventure project. The project does not use a complete third-party game engine.

## Requirements

- CMake 3.16+
- A C++17 compiler
- Git (when CMake must fetch SDL2)
- SDL2 2.30.11 (found locally or fetched automatically)

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build --output-on-failure
```

CMake fetches SDL2 if no system SDL2 package is found. To use a system installation, configure with `-DUTS_FETCH_SDL2=OFF`.

Run the application from the repository root so it can read `config/game.cfg`:

- Linux: `./build/under_the_syndicate`
- macOS: `./build/under_the_syndicate`
- Windows: `build\\Release\\under_the_syndicate.exe` with a Visual Studio generator, or `build\\under_the_syndicate.exe` with a single-configuration generator.

The SDL2 runtime now creates an OpenGL 2.1 context and presents a third-person procedural city greybox. The desktop renderer includes a follow camera, mouse look, keyboard/controller/touch movement mapping, buildings, roads, sidewalks, street props and a placeholder player model. It is a playable movement/rendering prototype, not the complete story game.

## Controls currently mapped

- WASD / arrow keys: movement actions
- Mouse: camera-look delta
- Space: jump action
- Shift: sprint action
- E: interact action
- Escape: pause action
- Controller: left stick movement, right stick look, A jump, X interact, left-stick click sprint, Start pause
- Touch: left-side virtual movement area; right-side swipe look

## Current engine systems

- PACE adaptive quality, visual LOD and simulation-tier policies.
- Per-entity staggered simulation scheduler.
- CPU frustum/AABB visibility test.
- Distance-based chunk activation and retention.
- SDL2 application lifecycle, shared input state and OpenGL 2.1 desktop renderer.
- Config, logging, timing and automated tests.

## Android status

The shared input model includes touchscreen actions, but the current renderer is desktop OpenGL 2.1 only. Android packaging, activity integration, a separate OpenGL ES 2.0 renderer backend and APK validation are not yet complete.

See `docs/development-roadmap.md`, `docs/performance-design.md`, and `assets/ASSET_SOURCES.md`.
