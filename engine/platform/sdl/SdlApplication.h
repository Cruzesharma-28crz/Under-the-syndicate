#pragma once
#include "core/Config.h"
#include "core/Input.h"
#include "core/Time.h"
#include <SDL.h>
#include <memory>
#include <string>

namespace uts::platform {
class SdlApplication {
public:
    SdlApplication();
    virtual ~SdlApplication();
    bool initialize(const std::string& title,const uts::core::Config& config);
    int run();
    void requestQuit() { running_=false; }
protected:
    virtual void onStart() {}
    virtual void onUpdate(float deltaSeconds,const uts::core::InputState& input) = 0;
    virtual void onRender() {}
    virtual void onShutdown() {}
    SDL_Window* window() const { return window_; }
private:
    void processEvents();
    void updateController();
    void updateTitle();
    SDL_Window* window_=nullptr;
    SDL_GLContext glContext_=nullptr;
    SDL_GameController* controller_=nullptr;
    bool running_=false;
    uts::core::InputState input_{};
    uts::core::Time time_{};
    std::string title_;
    float titleTimer_=0.0f;
    float targetFrameMs_=1000.0f/30.0f;
};
}
