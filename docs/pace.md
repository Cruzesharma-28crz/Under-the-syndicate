# PACE: performance policy foundation

PACE is a dependency-free C++17 subsystem migrated from the Project Zero prototype.

Implemented:
- Distance and projected-screen-size visual LOD classification.
- Visibility/occlusion policy.
- Mission/player importance bonuses.
- Critical, active, background and dormant simulation tiers.
- Detailed-physics and collision-proxy policy flags.
- Low/Balanced/High quality ceilings.
- CPU/GPU frame-time EMA, overload hysteresis and gradual recovery.
- Per-entity simulation update scheduling.

PACE does not render geometry, perform GPU occlusion queries, load LOD meshes, stream assets or integrate a physics engine. Those systems consume its policies later.

Source provenance: `Cruzesharma-28crz/project_zero`, branch `pace-prototype-v0.1`, commit `8d72c34ab44de0d31dd3be8c331dee2f938c876e`.
