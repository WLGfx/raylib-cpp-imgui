#include "app/app.hpp"
#include <iostream>
#include <raylib.h>

int main()
{
    wl::App app(1280, 720, "Hello world!");

    std::cout << "App() initialised" << std::endl;

    while (app.running())
    {
        app.update();
    }

    return 0;
}