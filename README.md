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

The SDL2 runtime currently provides a resizable application window, event loop, keyboard/mouse/controller input, basic touchscreen input mapping, frame timing, FPS title display, configuration and logging. The renderer and gameplay systems are still under development; this application window is not yet the playable game.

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
- SDL2 application lifecycle and shared input state.
- Config, logging, timing and automated tests.

## Android status

The shared input model includes touchscreen actions and SDL2 can be built as an Android dependency, but Android packaging, activity integration, GLES renderer setup and APK validation are not yet complete.

See `docs/development-roadmap.md`, `docs/performance-design.md`, and `assets/ASSET_SOURCES.md`.
