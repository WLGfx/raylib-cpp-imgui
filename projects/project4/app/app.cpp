#include "app.hpp"

#include "app/editor.hpp"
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

    editor = new Editor();
}

App::~App()
{
    delete editor;

    rlImGuiShutdown();

    CloseWindow();
}

void App::update()
{
    _running = !WindowShouldClose();

    if (_running)
    {
        editor->update();
    }
}

bool App::running()
{
    return _running;
}

} // namespace wl
