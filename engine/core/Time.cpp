#include "core/Time.h"
#include <algorithm>
#include <chrono>
namespace uts::core {
void Time::reset() {
    previous_=Clock::now(); elapsedSeconds_=0.0; fpsWindowSeconds_=0.0;
    framesInWindow_=0; deltaSeconds_=0.0f; fps_=0.0f;
}
void Time::tick() {
    const auto now=Clock::now();
    if (previous_==Clock::time_point{}) { previous_=now; return; }
    const std::chrono::duration<double> elapsed=now-previous_;
    previous_=now;
    deltaSeconds_=static_cast<float>(std::clamp(elapsed.count(),0.0,0.25));
    elapsedSeconds_+=deltaSeconds_;
    fpsWindowSeconds_+=elapsed.count();
    ++framesInWindow_;
    if (fpsWindowSeconds_>=0.5) {
        fps_=fpsWindowSeconds_>0.0?static_cast<float>(framesInWindow_/fpsWindowSeconds_):0.0f;
        fpsWindowSeconds_=0.0; framesInWindow_=0;
    }
}
}
