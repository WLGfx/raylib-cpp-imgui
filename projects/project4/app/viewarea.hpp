#ifndef WL_VIEWAREA_HPP
#define WL_VIEWAREA_HPP

#include "map.hpp"
#include <cstdint>

namespace wl {

    struct ViewArea
    {
        ViewArea();
        ~ViewArea();

        uint8_t *data = nullptr; // pointer to map data

        //void move_chunk(vec3i from, vec3i to);

        void _init_local_cache();
        void _clear_local_cache();

        // camera and controls
        Camera3D camera = {
            { 0.0f, 50.0f, 100.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
            45.0f,
            CAMERA_PERSPECTIVE
        };

        // LOD details for local cache and grid
        struct {
            int   shift    = 6;  // bits to shift lod (64 = 6)
            int   steps    = 2;  // chunks per lod step
            int   distance = 2;  // number of steps per lod half drop
        } lod;

        // grid position details
        struct {
            vec3i start,  // grid start and end
                  end,
                  center, // grid center position
                  old = {999,999,999};
        } pos;

        // map definition
        Map map;

        void update();

        private:

        vec3i _get_camera_position();
        void  _update_grid();
    };

} // namespace wl

#endif