#define SDL_MAIN_HANDLED
#include <SDL.h>
#include "core/Config.h"
#include "core/Logger.h"
#include "platform/sdl/SdlApplication.h"
#include <filesystem>

class UnderTheSyndicate final : public uts::platform::SdlApplication {
protected:
    void onStart() override {
        uts::core::Logger::instance().write(uts::core::LogLevel::Info,"UNDER THE SYNDICATE runtime started.");
    }
    void onUpdate(float,const uts::core::InputState&) override {}
    void onShutdown() override {
        uts::core::Logger::instance().write(uts::core::LogLevel::Info,"Runtime shutting down.");
    }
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
