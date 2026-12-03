#define SDL_MAIN_HANDLED
#include "platform/sdl/SdlApplication.h"
#include "core/Logger.h"
#include <algorithm>
#include <cmath>
#include <sstream>

namespace uts::platform {
using uts::core::GameAction;
SdlApplication::SdlApplication() = default;
SdlApplication::~SdlApplication() {
    if (controller_) SDL_GameControllerClose(controller_);
    if (glContext_) SDL_GL_DeleteContext(glContext_);
    if (window_) SDL_DestroyWindow(window_);
    SDL_Quit();
}
bool SdlApplication::initialize(const std::string& title,const uts::core::Config& config) {
    title_=title;
    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER|SDL_INIT_EVENTS|SDL_INIT_TIMER)!=0) {
        uts::core::Logger::instance().write(uts::core::LogLevel::Error,SDL_GetError()); return false;
    }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE,0);
    const int width=std::clamp(config.getInt("window.width",960),640,3840);
    const int height=std::clamp(config.getInt("window.height",540),360,2160);
    Uint32 flags=SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI|SDL_WINDOW_OPENGL;
    if (config.getBool("window.fullscreen",false)) flags|=SDL_WINDOW_FULLSCREEN_DESKTOP;
    window_=SDL_CreateWindow(title.c_str(),SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,width,height,flags);
    if (!window_) { uts::core::Logger::instance().write(uts::core::LogLevel::Error,SDL_GetError()); return false; }
    glContext_=SDL_GL_CreateContext(window_);
    if (!glContext_) { uts::core::Logger::instance().write(uts::core::LogLevel::Error,SDL_GetError()); return false; }
    SDL_GL_MakeCurrent(window_,glContext_);
    SDL_GL_SetSwapInterval(0);
    if (SDL_NumJoysticks()>0 && SDL_IsGameController(0)) {
        controller_=SDL_GameControllerOpen(0);
        if (!controller_) uts::core::Logger::instance().write(uts::core::LogLevel::Warning,SDL_GetError());
    }
    SDL_StartTextInput();
    targetFrameMs_=1000.0f/static_cast<float>(std::clamp(config.getInt("performance.target_fps",30),15,120));
    time_.reset();
    uts::core::Logger::instance().write(uts::core::LogLevel::Info,"SDL application initialized.");
    return true;
}
void SdlApplication::processEvents() {
    input_.clearTransient();
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type==SDL_QUIT) running_=false;
        else if (event.type==SDL_KEYDOWN || event.type==SDL_KEYUP) {
            const bool down=event.type==SDL_KEYDOWN;
            if (event.key.repeat) continue;
            switch(event.key.keysym.sym) {
                case SDLK_w: case SDLK_UP: input_.set(GameAction::MoveForward,down); break;
                case SDLK_s: case SDLK_DOWN: input_.set(GameAction::MoveBackward,down); break;
                case SDLK_a: case SDLK_LEFT: input_.set(GameAction::MoveLeft,down); break;
                case SDLK_d: case SDLK_RIGHT: input_.set(GameAction::MoveRight,down); break;
                case SDLK_SPACE: input_.set(GameAction::Jump,down); break;
                case SDLK_LSHIFT: case SDLK_RSHIFT: input_.set(GameAction::Sprint,down); break;
                case SDLK_e: input_.set(GameAction::Interact,down); break;
                case SDLK_ESCAPE: input_.set(GameAction::Pause,down); break;
                default: break;
            }
        } else if (event.type==SDL_MOUSEMOTION) {
            input_.lookX+=static_cast<float>(event.motion.xrel);
            input_.lookY+=static_cast<float>(event.motion.yrel);
        } else if (event.type==SDL_CONTROLLERBUTTONDOWN || event.type==SDL_CONTROLLERBUTTONUP) {
            const bool down=event.type==SDL_CONTROLLERBUTTONDOWN;
            switch(event.cbutton.button) {
                case SDL_CONTROLLER_BUTTON_A: input_.set(GameAction::Jump,down); break;
                case SDL_CONTROLLER_BUTTON_X: input_.set(GameAction::Interact,down); break;
                case SDL_CONTROLLER_BUTTON_LEFTSTICK: input_.set(GameAction::Sprint,down); break;
                case SDL_CONTROLLER_BUTTON_START: input_.set(GameAction::Pause,down); break;
                default: break;
            }
        } else if (event.type==SDL_FINGERDOWN || event.type==SDL_FINGERMOTION || event.type==SDL_FINGERUP) {
            const bool down=event.type!=SDL_FINGERUP;
            const float x=event.tfinger.x, y=event.tfinger.y;
            if (x<0.45f) {
                input_.moveX=down?std::clamp((x-0.22f)*5.0f,-1.0f,1.0f):0.0f;
                input_.moveY=down?std::clamp((0.72f-y)*5.0f,-1.0f,1.0f):0.0f;
                input_.set(GameAction::MoveForward,input_.moveY>0.15f);
                input_.set(GameAction::MoveBackward,input_.moveY< -0.15f);
                input_.set(GameAction::MoveLeft,input_.moveX< -0.15f);
                input_.set(GameAction::MoveRight,input_.moveX>0.15f);
            } else if (down) {
                input_.lookX+=event.tfinger.dx*900.0f;
                input_.lookY+=event.tfinger.dy*600.0f;
            }
        }
    }
    updateController();
}
void SdlApplication::updateController() {
    if (!controller_) return;
    const auto axis=[](Sint16 v){ const float n=static_cast<float>(v)/32767.0f; return std::fabs(n)<0.18f?0.0f:n; };
    input_.moveX=axis(SDL_GameControllerGetAxis(controller_,SDL_CONTROLLER_AXIS_LEFTX));
    input_.moveY=-axis(SDL_GameControllerGetAxis(controller_,SDL_CONTROLLER_AXIS_LEFTY));
    input_.lookX+=axis(SDL_GameControllerGetAxis(controller_,SDL_CONTROLLER_AXIS_RIGHTX))*12.0f;
    input_.lookY+=axis(SDL_GameControllerGetAxis(controller_,SDL_CONTROLLER_AXIS_RIGHTY))*12.0f;
    input_.set(GameAction::MoveForward,input_.moveY>0.15f);
    input_.set(GameAction::MoveBackward,input_.moveY< -0.15f);
    input_.set(GameAction::MoveLeft,input_.moveX< -0.15f);
    input_.set(GameAction::MoveRight,input_.moveX>0.15f);
}
void SdlApplication::updateTitle() {
    std::ostringstream stream; stream<<title_<<" | "<<static_cast<int>(time_.fps()+0.5f)<<" FPS";
    SDL_SetWindowTitle(window_,stream.str().c_str());
}
int SdlApplication::run() {
    if (!window_) return 1;
    running_=true; onStart();
    while(running_) {
        const Uint64 frameStart=SDL_GetTicks64();
        processEvents();
        time_.tick();
        onUpdate(time_.deltaSeconds(),input_);
        onRender();
        SDL_GL_SwapWindow(window_);
        titleTimer_+=time_.deltaSeconds();
        if (titleTimer_>=0.5f) { updateTitle(); titleTimer_=0.0f; }
        const Uint64 frameElapsed=SDL_GetTicks64()-frameStart;
        if (frameElapsed<static_cast<Uint64>(targetFrameMs_))
            SDL_Delay(static_cast<Uint32>(targetFrameMs_-static_cast<float>(frameElapsed)));
    }
    onShutdown();
    return 0;
}
}
