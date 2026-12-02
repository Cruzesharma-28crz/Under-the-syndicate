#ifdef NDEBUG
#undef NDEBUG
#endif
#include "world/ChunkManager.h"
#include "world/Frustum.h"
#include <array>
#include <cassert>

void runWorldTests() {
    using namespace uts::world;

    Frustum frustum;
    frustum.planes = std::array<Plane, 6>{{
        Plane{Vec3{ 1.0f, 0.0f, 0.0f}, 10.0f},
        Plane{Vec3{-1.0f, 0.0f, 0.0f}, 10.0f},
        Plane{Vec3{ 0.0f, 1.0f, 0.0f}, 10.0f},
        Plane{Vec3{ 0.0f,-1.0f, 0.0f}, 10.0f},
        Plane{Vec3{ 0.0f, 0.0f, 1.0f}, 10.0f},
        Plane{Vec3{ 0.0f, 0.0f,-1.0f}, 10.0f}
    }};

    assert(frustum.intersects(Aabb{Vec3{-1.0f,-1.0f,-1.0f}, Vec3{1.0f,1.0f,1.0f}}));
    assert(!frustum.intersects(Aabb{Vec3{20.0f,20.0f,20.0f}, Vec3{22.0f,22.0f,22.0f}}));

    ChunkManager chunks(1, 2);
    const auto first = chunks.update({0, 0});
    assert(first.activate.size() == 9);
    assert(chunks.activeCount() == 9);

    const auto second = chunks.update({1, 0});
    assert(second.activate.size() == 3);
    assert(chunks.isActive({0, 0}));

    const auto third = chunks.update({10, 10});
    assert(!third.deactivate.empty());
    assert(chunks.activeCount() == 9);
}
