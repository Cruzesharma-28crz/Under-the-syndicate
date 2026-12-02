# Development roadmap

1. Foundation: PACE, culling and chunk lifecycle; CI and tests.
2. Platform: SDL2 window, input abstraction, controller support and timing.
3. Graphics: OpenGL capability detection, resource loading, camera, materials, batching, texture atlases, mesh LOD, baked lighting and limited shadows.
4. World: streamed city districts, roads, buildings, traffic and environment.
5. Player: third-person movement, camera, interaction and animation.
6. Vehicles: enter/exit, driving, collision response and damage presentation.
7. NPC simulation: pedestrian navigation, traffic behaviour and PACE scheduling.
8. Game systems: HUD, minimap, menus, settings, subtitles, missions and save/load.
9. Story: implement only the approved Alex/Michael/Viper Syndicate narrative.
10. Ports and optimisation: Windows/Linux release builds, Android build, input adaptation and hardware profiling.

Each milestone must build and pass tests before the next system is layered on.
