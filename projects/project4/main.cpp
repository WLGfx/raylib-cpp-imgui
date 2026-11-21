#include "app/wl_app.hpp"
#include <raylib.h>

int main() 
{
    wl::App app(1280, 720, "Hello world!");

    while (app.running()) 
    {
        app.update();
    }

    return 0;
}