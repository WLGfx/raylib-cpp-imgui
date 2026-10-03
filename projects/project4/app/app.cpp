#include "app.hpp"

namespace wl
{

App::App(int width, int height, const char* title)
    : _running(true)
{
    InitWindow(width, height, title);
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetTargetFPS(60);
}

void App::update()
{
    _running = !WindowShouldClose();

    if (_running)
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        EndDrawing();
    }
}

bool App::running()
{
    return _running;
}

} // namespace wl
