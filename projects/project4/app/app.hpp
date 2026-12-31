#ifndef WL_APP_HPP
#define WL_APP_HPP

#include <raylib.h>

#include "editor.hpp"

namespace wl
{
    struct App
    {
        App(int width, int height, const char* title);
        ~App();

        bool running();
        void update();

        Editor *editor = nullptr;

        private:
        bool _running;
    };
} // namespace wl

#endif