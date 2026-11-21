#ifndef WL_EDITOR_HPP
#define WL_EDITOR_HPP

#include <raylib.h>

namespace wl {
    struct vec3i { int x, y, z; };

    struct ViewArea
    {
        Camera3D camera = {
            { 0.0f, 10.0f, 10.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
            45.0f,
            CAMERA_PERSPECTIVE
        };

        int     lod_shift    = 6;  // bits to shift lod (64 = 6)
        int     lod_steps    = 1;  // chunks per lod step
        int     lod_distance = 1;  // number of steps per lod half drop

        vec3i pos_start,  // grid start and end
              pos_end, 
              pos_center, // grid center position
              pos_old = {999,999,999};

        vec3i get_camera_position();
        void update_grid();
    };

    struct Editor
    {
        Editor();
        ~Editor();

        ViewArea   view;

        void update();
        void _update_view();
        void _show_ui();

        struct UI {
            float scale = 2.0f;
        } ui;

        private:
        void _draw_grid_outline();
    };

} // namespace wl

#endif