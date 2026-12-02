#include "pace/AdaptiveController.h"
#include <algorithm>
namespace pace {
AdaptiveController::AdaptiveController(float target):targetFrameMs_(std::max(1.0f,target)){setPreset(GraphicsPreset::Balanced);}
void AdaptiveController::setPreset(GraphicsPreset p){
 switch(p){case GraphicsPreset::Low:presetCeiling_=0.60f;break;case GraphicsPreset::Balanced:presetCeiling_=0.82f;break;case GraphicsPreset::High:presetCeiling_=1.0f;break;}
 if(!adaptiveEnabled_) qualityScale_=presetCeiling_; else {qualityScale_=std::min(qualityScale_,presetCeiling_);if(qualityScale_<0.35f)qualityScale_=0.35f;}
}
void AdaptiveController::setAdaptiveEnabled(bool enabled){adaptiveEnabled_=enabled;overloadSamples_=headroomSamples_=0;if(!enabled)qualityScale_=presetCeiling_;}
void AdaptiveController::submitSample(const PerformanceSample& s){
 constexpr float a=0.15f;
 if(s.cpuFrameMs>0){cpuEmaMs_=hasCpuSample_?a*s.cpuFrameMs+(1-a)*cpuEmaMs_:s.cpuFrameMs;hasCpuSample_=true;}
 if(s.gpuFrameMs>0){gpuEmaMs_=hasGpuSample_?a*s.gpuFrameMs+(1-a)*gpuEmaMs_:s.gpuFrameMs;hasGpuSample_=true;}
 if(!adaptiveEnabled_||!hasCpuSample_)return;
 const float measured=hasGpuSample_?std::max(cpuEmaMs_,gpuEmaMs_):cpuEmaMs_;
 if(measured>targetFrameMs_*1.08f){++overloadSamples_;headroomSamples_=0;}
 else if(measured<targetFrameMs_*0.82f){++headroomSamples_;overloadSamples_=0;}
 else{overloadSamples_=headroomSamples_=0;}
 if(overloadSamples_>=8){qualityScale_=std::max(0.35f,qualityScale_-0.05f);overloadSamples_=0;}
 else if(headroomSamples_>=30){qualityScale_=std::min(presetCeiling_,qualityScale_+0.025f);headroomSamples_=0;}
}
}
