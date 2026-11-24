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
        SDL2pp::Point(2, 77)
    });
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(2, 152)
    });
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(132, 2)
    });
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(132, 77)
    });
    this->settings.push_back(Setting{
        "placeholdier",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(132, 152)
    });
    this->settings.push_back(Setting{
        "salir",
        SDL2pp::Point(tamanio_setting),
        SDL2pp::Point(67, 227)
    });
}

void MenuSettings::actualizar_menu(
    SDL2pp::Point tamanio_ventana, std::optional<SDL2pp::Point> clic) {
    
}

void MenuSettings::dibujar_menu(SDL2pp::Renderer& renderer) {

}

void MenuSettings::dibujar_icono(SDL2pp::Renderer& renderer) {

}
