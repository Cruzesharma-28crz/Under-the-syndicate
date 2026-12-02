# Architecture

- `game/`: story, missions, characters and authored world data.
- `engine/core/`: application lifetime, timing, logging and platform contracts.
- `engine/graphics/`: renderer, resources, materials, render queues and lighting.
- `engine/world/`: world coordinates, frustum culling and streaming.
- `engine/pace/`: adaptive quality and simulation scheduling policies.
- `engine/entities/`, `vehicles/`, `ai/`, `physics/`: simulation systems.
- `platform/`: Windows, Linux and Android implementations.

PACE produces policies; owning systems execute them. The renderer owns batching, instancing, texture atlases, mesh LOD selection, baked-lighting support and shadow budgets. The world system owns chunk lifetime.

## Current state
Implemented: PACE policy layer, AABB/frustum intersection and distance-based chunk activation/retention. Not implemented yet: renderer, GPU timing, physics integration, NPC runtime or playable application.
