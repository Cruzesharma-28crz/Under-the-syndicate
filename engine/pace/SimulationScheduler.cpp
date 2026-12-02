#include "pace/SimulationScheduler.h"
#include <algorithm>
namespace pace {
bool SimulationScheduler::shouldUpdate(std::uint32_t id,const SimulationPolicy& p,float dt){
 if(p.tier==SimulationTier::Dormant&&!p.runAI)return false;
 float& elapsed=accumulatedTime_[id];elapsed+=std::max(0.0f,dt);
 const float interval=std::max(0.001f,p.updateIntervalSeconds);
 if(elapsed+0.000001f<interval)return false;
 elapsed-=interval;if(elapsed>interval*4.0f)elapsed=interval;return true;
}
void SimulationScheduler::forget(std::uint32_t id){accumulatedTime_.erase(id);}
void SimulationScheduler::clear(){accumulatedTime_.clear();}
}
