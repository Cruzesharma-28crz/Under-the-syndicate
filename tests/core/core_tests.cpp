#include "core/Config.h"
#include "core/Input.h"
#include <cassert>
#include <filesystem>
#include <fstream>

void runCoreTests() {
    uts::core::Config config;
    config.setDefaults();
    assert(config.getInt("window.width",0)==960);
    assert(config.getBool("window.fullscreen",true)==false);
    assert(config.getString("graphics.quality","")== "low");
    const auto path=std::filesystem::temp_directory_path()/"uts-core-test.cfg";
    { std::ofstream out(path); out<<"window.width=1280\nwindow.fullscreen=yes\ninvalid-line\n"; }
    assert(config.load(path));
    assert(config.getInt("window.width",0)==1280);
    assert(config.getBool("window.fullscreen",false));
    uts::core::InputState input;
    input.set(uts::core::GameAction::Jump,true);
    assert(input.action(uts::core::GameAction::Jump));
    input.clearTransient();
    std::error_code ec; std::filesystem::remove(path,ec);
}
