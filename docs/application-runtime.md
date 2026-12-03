# SDL2 Application Runtime

The desktop application target is `under_the_syndicate`. It owns SDL initialization, window lifetime, the event loop, controller discovery, input event translation and frame pacing. Gameplay receives a platform-independent `InputState` through the application update callback.

## Core services

- `Logger`: serialized console and optional file output.
- `Config`: simple key/value configuration with defaults and safe typed reads.
- `Time`: steady-clock delta time, elapsed time and rolling FPS estimate.
- `InputState`: shared gameplay action flags and analog movement/look values.

## SDL2 integration

CMake first looks for an installed SDL2 package. If none is available and `UTS_FETCH_SDL2` is enabled, it fetches the pinned SDL2 2.30.11 source release. Set `UTS_FETCH_SDL2=OFF` to require a system package.

The current SDL platform adapter maps keyboard, mouse, SDL game-controller events/axes and a basic two-region touchscreen gesture model into the shared input state. The window title reports measured FPS. The loop applies a configurable frame cap (default 30 FPS) to avoid an uncapped idle loop.

## Scope boundary

This milestone is the application/input/runtime shell. It does not yet create an OpenGL context, render a scene, move a player entity or provide gameplay menus. Those are subsequent integrated runtime systems and must be tested separately before being described as complete.
