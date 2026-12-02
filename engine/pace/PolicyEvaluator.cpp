#include "pace/PolicyEvaluator.h"
#include <algorithm>
namespace pace {
VisualLOD PolicyEvaluator::chooseLOD(const EntityView& e,float q) const {
 if(!e.inView||e.occluded) return VisualLOD::Hidden;
 q=std::clamp(q,0.35f,1.0f);
 const float d=std::max(0.0f,e.distanceMeters), s=std::clamp(e.projectedScreenFraction,0.0f,1.0f);
 const float bonus=(e.importance.missionCritical?35.0f:0.0f)+(e.importance.playerRelated?25.0f:0.0f)+std::clamp(e.importance.visual,0.0f,1.0f)*20.0f;
 const float adjusted=std::max(0.0f,d-bonus);
 if(adjusted<=12.0f*q||s>=0.28f) return VisualLOD::Full;
 if(adjusted<=35.0f*q||s>=0.10f) return VisualLOD::Medium;
 if(adjusted<=100.0f*q||s>=0.025f) return VisualLOD::Low;
 return VisualLOD::Impostor;
}
SimulationTier PolicyEvaluator::chooseSimulationTier(const EntityView& e) const {
 if(e.importance.missionCritical||e.importance.playerRelated||e.distanceMeters<=22.0f) return SimulationTier::Critical;
 if(e.distanceMeters<=85.0f) return SimulationTier::Active;
 if(e.distanceMeters<=260.0f) return SimulationTier::Background;
 return SimulationTier::Dormant;
}
EntityPolicy PolicyEvaluator::evaluate(const EntityView& e,float q) const {
 EntityPolicy p; p.render.lod=chooseLOD(e,q); p.render.render=p.render.lod!=VisualLOD::Hidden;
 p.render.castShadows=p.render.render&&p.render.lod<=VisualLOD::Medium;
 switch(p.render.lod) {
 case VisualLOD::Full:p.render.textureScale=1.0f;break;
 case VisualLOD::Medium:p.render.textureScale=0.75f;break;
 case VisualLOD::Low:p.render.textureScale=0.5f;break;
 case VisualLOD::Impostor:p.render.textureScale=0.25f;break;
 case VisualLOD::Hidden:p.render.textureScale=0.0f;break;
 }
 p.simulation.tier=chooseSimulationTier(e);
 switch(p.simulation.tier) {
 case SimulationTier::Critical:p.simulation.runAI=true;p.simulation.detailedPhysics=true;p.simulation.updateIntervalSeconds=1.0f/60.0f;break;
 case SimulationTier::Active:p.simulation.runAI=true;p.simulation.detailedPhysics=true;p.simulation.updateIntervalSeconds=1.0f/30.0f;break;
 case SimulationTier::Background:p.simulation.runAI=true;p.simulation.detailedPhysics=false;p.simulation.updateIntervalSeconds=0.25f;break;
 case SimulationTier::Dormant:p.simulation.runAI=false;p.simulation.detailedPhysics=false;p.simulation.updateIntervalSeconds=1.0f;break;
 }
 p.simulation.preserveCollisionProxy=e.collisionRelevant; return p;
}
}
