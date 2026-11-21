#include "wl_app.hpp"

#include "rlImGui.h"
#include <raylib.h>

namespace wl
{

App::App(int width, int height, const char* title)
    : _running(true)
{
    InitWindow(width, height, title);
    SetWindowState(FLAG_WINDOW_RESIZABLE);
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
        BeginDrawing();
        ClearBackground(DARKBROWN);

        editor.update();

        EndDrawing();
    }
}

bool App::running()
{
    return _running;
}

} // namespace wl
