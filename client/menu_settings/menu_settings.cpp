#include "menu_settings.h"

MenuSettings::MenuSettings():
    tamanio(260, 300),
    tamanio_setting(126, 71)
{
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(2, 2)
    });
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(2, 2)
    });
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(2, 2)
    });
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(2, 2)
    });
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(2, 2)
    });
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(2, 2)
    });
    this->settings.push_back(Setting{
        "salir",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(2, 2)
    });
}