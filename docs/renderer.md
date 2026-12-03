# Renderer milestone

The first desktop renderer uses the OpenGL 2.1 compatibility API so it can run on older integrated graphics that do not expose modern shader/VAO features. SDL2 owns window/context creation and buffer presentation.

## Included in this milestone

- Perspective projection and third-person follow camera.
- Mouse-look camera orbit.
- Procedural low-poly city block with intersecting roads, lane markings, sidewalks, buildings, lit window bands, trees, streetlights and parked vehicles.
- A placeholder third-person player model driven by the shared movement input.
- Depth testing, back-face culling, fixed-function lighting and distance fog.
- Conservative scene complexity intended for a 30 FPS target on older desktop hardware.

## Compatibility boundary

This is the legacy desktop OpenGL renderer. It targets OpenGL 2.1 compatibility and does not require GLSL, VAOs or instancing. It is not the Android renderer. Android will need an OpenGL ES 2.0 backend sharing the same scene/game data; do not assume desktop OpenGL calls can be used in an APK.

The procedural geometry is a visual greybox, not final licensed art. The current character is a placeholder and the cars/buildings are static scene props. This milestone does not yet contain the story cutscenes, mission scripting, NPC AI, traffic simulation, audio, save system or complete game content.
