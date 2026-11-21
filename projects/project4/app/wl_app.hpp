#ifndef WL_APP_HPP
#define WL_APP_HPP

#include <raylib.h>

#include "wl_editor.hpp"

namespace wl
{
    struct vec3i;
    
    struct App
    {
        App(int width, int height, const char* title);
        ~App();

        Editor editor;
        
        void update();
        bool running();
        
        private:
        bool _running;
    };
    
} // namespace wl

#endif