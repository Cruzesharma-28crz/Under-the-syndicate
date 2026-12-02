#ifdef NDEBUG
#undef NDEBUG
#endif
#include "world/ChunkManager.h"
#include "world/Frustum.h"
#include <cassert>
void runWorldTests(){
 using namespace uts::world;
 Frustum f;
 f.planes = {
  {{1,0,0},10}, {{-1,0,0},10},
  {{0,1,0},10}, {{0,-1,0},10},
  {{0,0,1},10}, {{0,0,-1},10}
 };
 assert(f.intersects({{-1,-1,-1},{1,1,1}}));
 assert(!f.intersects({{20,20,20},{22,22,22}}));
 ChunkManager chunks(1,2);
 auto first=chunks.update({0,0});
 assert(first.activate.size()==9);
 assert(chunks.activeCount()==9);
 auto second=chunks.update({1,0});
 assert(second.activate.size()==3);
 assert(chunks.isActive({0,0}));
 auto third=chunks.update({10,10});
 assert(!third.deactivate.empty());
 assert(chunks.activeCount()==9);
}
