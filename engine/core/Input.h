#pragma once
#include <array>
namespace uts::core {
enum class GameAction { MoveForward, MoveBackward, MoveLeft, MoveRight, Jump, Sprint, Interact, Pause, Count };
struct InputState {
    std::array<bool,static_cast<unsigned>(GameAction::Count)> actions{};
    float lookX=0.0f, lookY=0.0f;
    float moveX=0.0f, moveY=0.0f;
    bool action(GameAction value) const { return actions[static_cast<unsigned>(value)]; }
    void set(GameAction value,bool down) { actions[static_cast<unsigned>(value)]=down; }
    void clearTransient() { lookX=0.0f; lookY=0.0f; }
};
}
