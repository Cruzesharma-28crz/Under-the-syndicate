#pragma once
#include "pace/Types.h"
namespace pace {
class AdaptiveController {
public:
 explicit AdaptiveController(float targetFrameMs=33.33f);
 void setPreset(GraphicsPreset preset);
 void setAdaptiveEnabled(bool enabled);
 void submitSample(const PerformanceSample& sample);
 float qualityScale() const{return qualityScale_;}
 float targetFrameMs() const{return targetFrameMs_;}
 bool adaptiveEnabled() const{return adaptiveEnabled_;}
private:
 float targetFrameMs_,qualityScale_=0.80f,presetCeiling_=0.80f,cpuEmaMs_=0.0f,gpuEmaMs_=0.0f;
 bool hasCpuSample_=false,hasGpuSample_=false,adaptiveEnabled_=true;
 unsigned overloadSamples_=0,headroomSamples_=0;
};
}
