#define SDL_MAIN_HANDLED
#include <SDL.h>
#include "core/Config.h"
#include "core/Logger.h"
#include "platform/sdl/SdlApplication.h"
#include "render/LegacyRenderer.h"
#include <algorithm>
#include <cmath>

class UnderTheSyndicate final : public uts::platform::SdlApplication {
public:
    ~UnderTheSyndicate() override { renderer_.shutdown(); }
protected:
    void onStart() override {
        uts::core::Logger::instance().write(uts::core::LogLevel::Info,"UNDER THE SYNDICATE renderer started.");
        renderer_.initialize();
        SDL_SetRelativeMouseMode(SDL_TRUE);
    }
    void onUpdate(float deltaSeconds,const uts::core::InputState& input) override {
        cameraYaw_ += input.lookX * 0.12f;
        cameraPitch_ = std::clamp(cameraPitch_ + input.lookY * 0.10f,-18.0f,28.0f);
        float forward = input.moveY;
        float strafe = input.moveX;
        if (input.action(uts::core::GameAction::MoveForward)) forward = 1.0f;
        if (input.action(uts::core::GameAction::MoveBackward)) forward = -1.0f;
        if (input.action(uts::core::GameAction::MoveLeft)) strafe = -1.0f;
        if (input.action(uts::core::GameAction::MoveRight)) strafe = 1.0f;
        const float length = std::sqrt(forward * forward + strafe * strafe);
        if (length > 1.0f) { forward /= length; strafe /= length; }
        const float radians = cameraYaw_ * 0.01745329252f;
        const float speed = input.action(uts::core::GameAction::Sprint) ? 8.0f : 4.5f;
        playerX_ += (std::sin(radians) * forward + std::cos(radians) * strafe) * speed * deltaSeconds;
        playerZ_ += (-std::cos(radians) * forward + std::sin(radians) * strafe) * speed * deltaSeconds;
        if (length > 0.08f) playerYaw_ = cameraYaw_ + std::atan2(strafe,forward) * 57.2957795f;
    }
    void onRender() override {
        int width=1,height=1;
        SDL_GL_GetDrawableSize(window(),&width,&height);
        renderer_.resize(width,height);
        renderer_.render(playerX_,playerZ_,playerYaw_,cameraYaw_,cameraPitch_);
    }
    void onShutdown() override {
        SDL_SetRelativeMouseMode(SDL_FALSE);
        uts::core::Logger::instance().write(uts::core::LogLevel::Info,"Renderer shutting down.");
    }
private:
    uts::render::LegacyRenderer renderer_;
    float playerX_=0.0f,playerZ_=0.0f,playerYaw_=0.0f;
    float cameraYaw_=0.0f,cameraPitch_=0.0f;
};

int main(int argc,char** argv) {
    (void)argc; (void)argv;
    SDL_SetMainReady();
    uts::core::Logger::instance().open("logs/uts.log");
    uts::core::Config config;
    config.setDefaults();
    config.load("config/game.cfg");
    UnderTheSyndicate app;
    if (!app.initialize("UNDER THE SYNDICATE",config)) return 1;
    return app.run();
}
