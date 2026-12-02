# Performance design

Target baseline: Intel Core i3-M 370-class CPU, 8 GB RAM and integrated graphics. Initial target: stable 30 FPS (33.33 ms frame budget), to be verified by profiling on actual hardware.

Required techniques:
- Frustum culling using world-space bounds before draw submission.
- Distance and projected-size LOD, with importance protection for mission-critical entities.
- Chunk-based world streaming with a retention radius to reduce load/unload thrashing.
- Renderer-side batching/instancing and material grouping.
- Texture atlases where they reduce state changes and memory use.
- Baked/static lighting for suitable environment geometry.
- Strict shadow distance, resolution and caster budgets.
- NPC simulation tiers and staggered updates.
- Profiling-driven asset budgets and adaptive quality scaling.

Current status: PACE LOD/simulation policy, adaptive quality, scheduler, CPU frustum/AABB test and chunk activation/retention are implemented. GPU rendering techniques remain required renderer milestones.
