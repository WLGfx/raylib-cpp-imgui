#ifndef WL_GENERAL_HPP
#define WL_GENERAL_HPP

namespace wl {

    bool load_prefs();
    bool save_prefs();

    struct Prefs {
        int error = 0;
    };

}

#endif