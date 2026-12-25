#include "app.hpp"

#include "rlImGui.h"
#include <raylib.h>

namespace wl
{

App::App(int width, int height, const char* title)
    : _running(true)
{
    InitWindow(width, height, title);
    SetWindowState(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_MAXIMIZED);
    SetTargetFPS(60);

    rlImGuiSetup(true);
}

App::~App()
{
    rlImGuiShutdown();

    CloseWindow();
}

void App::update()
{
    _running = !WindowShouldClose();

    if (_running)
    {
        editor.update();
    }
}

bool App::running()
{
    return _running;
}

} // namespace wl
