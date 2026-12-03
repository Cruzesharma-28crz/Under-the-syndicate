#pragma once
#include <chrono>
namespace uts::core {
class Time {
public:
    void reset();
    void tick();
    float deltaSeconds() const { return deltaSeconds_; }
    double elapsedSeconds() const { return elapsedSeconds_; }
    float fps() const { return fps_; }
private:
    using Clock=std::chrono::steady_clock;
    Clock::time_point previous_{};
    double elapsedSeconds_=0.0;
    double fpsWindowSeconds_=0.0;
    unsigned framesInWindow_=0;
    float deltaSeconds_=0.0f;
    float fps_=0.0f;
};
}
