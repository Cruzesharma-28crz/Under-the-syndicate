#ifdef NDEBUG
#undef NDEBUG
#endif
#include "pace/AdaptiveController.h"
#include "pace/PolicyEvaluator.h"
#include "pace/SimulationScheduler.h"
#include <cassert>
#include <cmath>
void runPaceTests(){
 using namespace pace;
 PolicyEvaluator eval;
 EntityView near;near.id=1;near.distanceMeters=5;near.projectedScreenFraction=.2f;near.importance.playerRelated=true;
 auto np=eval.evaluate(near);
 assert(np.render.lod==VisualLOD::Full);
 assert(np.simulation.tier==SimulationTier::Critical);
 assert(np.simulation.detailedPhysics);
 EntityView far;far.id=2;far.distanceMeters=400;far.projectedScreenFraction=.001f;
 auto fp=eval.evaluate(far);
 assert(fp.render.lod==VisualLOD::Impostor);
 assert(fp.simulation.tier==SimulationTier::Dormant);
 assert(!fp.simulation.runAI);
 EntityView hidden;hidden.id=3;hidden.inView=false;
 auto hp=eval.evaluate(hidden);
 assert(hp.render.lod==VisualLOD::Hidden&&!hp.render.render);
 EntityView landmark;landmark.id=4;landmark.distanceMeters=250;landmark.projectedScreenFraction=.35f;
 assert(eval.evaluate(landmark).render.lod==VisualLOD::Full);
 AdaptiveController controller(33.33f);
 const float initial=controller.qualityScale();
 for(int i=0;i<100;++i)controller.submitSample({50,0});
 assert(controller.qualityScale()<initial);
 controller.setAdaptiveEnabled(false);
 const float locked=controller.qualityScale();
 for(int i=0;i<100;++i)controller.submitSample({60,0});
 assert(std::fabs(controller.qualityScale()-locked)<.0001f);
 SimulationScheduler scheduler;
 SimulationPolicy bg;bg.tier=SimulationTier::Background;bg.updateIntervalSeconds=.25f;
 int updates=0;
 for(int i=0;i<60;++i)if(scheduler.shouldUpdate(99,bg,1.0f/60.0f))++updates;
 assert(updates>=3&&updates<=5);
}
