#pragma once
#include "pace/Types.h"
#include <cstdint>
#include <unordered_map>
namespace pace {
class SimulationScheduler {
public:
 bool shouldUpdate(std::uint32_t id,const SimulationPolicy& policy,float deltaSeconds);
 void forget(std::uint32_t id);
 void clear();
private:
 std::unordered_map<std::uint32_t,float> accumulatedTime_;
};
}
