#ifndef WL_EDITOR_HPP
#define WL_EDITOR_HPP

#include "viewarea.hpp"
#include <raylib.h>
//#include "wl_general.hpp"
//#include "wl_curves.hpp"

namespace wl {

    struct Editor
    {
        Editor();
        ~Editor();

        ViewArea view;

        void update();

        void _update_3d_view();
        void _show_ui();

        void _ui_main();
        void _ui_map();

        struct UI {
            float scale = 3.0f;
            bool active = true;
            int fps = 60;
            int current_noise_selected = -1;
            int preview_noise_size = 256;
        } ui;

        void _init_noise_preview();
        
        private:

        void _del_noise_preview();
        void _update_noise_preview();
        Image     _noise_preview_image = {0};
        Texture2D _noise_preview_texture = {0};
    };

} // namespace wl

#endif