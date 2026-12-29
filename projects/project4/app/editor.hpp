#ifndef WL_EDITOR_HPP
#define WL_EDITOR_HPP

#include "viewarea.hpp"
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
            float scale = 1.5f;
            bool active = false;
            int fps = 60;
            int current_noise_selected = -1;
        } ui;

        private:
    };

} // namespace wl

#endif