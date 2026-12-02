#include "pace/AdaptiveController.h"
#include "pace/PolicyEvaluator.h"
#include "pace/SimulationScheduler.h"
#include <iomanip>
#include <iostream>
#include <vector>
int main(){
 using namespace pace;PolicyEvaluator evaluator;AdaptiveController controller(33.33f);SimulationScheduler scheduler;
 const std::vector<EntityView> scene={{1,4,.32f,true,false,true,{1,1,true,true}},{2,18,.12f,true,false,true,{.3f,.5f,false,false}},{3,62,.06f,true,false,false,{.1f,.2f,false,false}},{4,145,.012f,true,false,false,{0,.1f,false,false}},{5,340,.002f,true,false,false,{0,0,false,false}}};
 std::cout<<"UNDER THE SYNDICATE | PACE demo\nFrame budget: "<<controller.targetFrameMs()<<" ms\n";
 for(const auto& e:scene){auto p=evaluator.evaluate(e,controller.qualityScale());std::cout<<"Entity "<<e.id<<" | LOD "<<static_cast<int>(p.render.lod)<<" | simulation "<<static_cast<int>(p.simulation.tier)<<" | AI "<<(p.simulation.runAI?"on":"off")<<'\n';}
 for(int i=0;i<100;++i)controller.submitSample({42,0});
 std::cout<<"Quality after simulated sustained overload: "<<std::fixed<<std::setprecision(2)<<controller.qualityScale()<<'\n';
 SimulationPolicy bg;bg.tier=SimulationTier::Background;bg.updateIntervalSeconds=.25f;int updates=0;
 for(int i=0;i<60;++i)if(scheduler.shouldUpdate(42,bg,1.0f/60.0f))++updates;
 std::cout<<"Background updates per simulated second: "<<updates<<'\n';return 0;
}
