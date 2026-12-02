#pragma once
#include <cstddef>
#include <cstdint>
#include <unordered_set>
#include <vector>
namespace uts::world {
struct ChunkCoord{int x=0,z=0;bool operator==(const ChunkCoord& o)const{return x==o.x&&z==o.z;}};
struct ChunkCoordHash{std::size_t operator()(const ChunkCoord& c)const noexcept{
 const auto x=static_cast<std::uint32_t>(c.x),z=static_cast<std::uint32_t>(c.z);
 return (static_cast<std::size_t>(x)<<32U)^static_cast<std::size_t>(z);
}};
struct ChunkChanges{std::vector<ChunkCoord> activate,deactivate;};
class ChunkManager{
public:
 explicit ChunkManager(int activeRadius=2,int retentionRadius=3);
 ChunkChanges update(ChunkCoord playerChunk);
 bool isActive(ChunkCoord coord)const;
 std::size_t activeCount()const{return active_.size();}
 void clear(){active_.clear();}
private:
 int activeRadius_,retentionRadius_;
 std::unordered_set<ChunkCoord,ChunkCoordHash> active_;
};
}
