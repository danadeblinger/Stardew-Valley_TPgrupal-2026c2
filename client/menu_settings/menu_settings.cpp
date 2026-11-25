#include "menu_settings.h"

namespace RutasSettings{
    const char* const RUTA_ICONO = "client/Assets/Misc/settings_icono.png";
    const char* const RUTA_MENU = "client/Assets/Misc/setting.png";
    const char* const RUTA_SETTING = "client/Assets/Misc/menu_settings.png";
}

MenuSettings::MenuSettings(SDL2pp::Renderer& _renderer):
    renderer(_renderer),
    tamanio(260, 300),
    tamanio_setting(126, 71),
    textura_icono(_renderer, RutasSettings::RUTA_ICONO),
    textura_menu(_renderer, RutasSettings::RUTA_MENU),
    textura_setting(_renderer, RutasSettings::RUTA_SETTING)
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

SDL2pp::Rect MenuSettings::rectangulo_menu(SDL2pp::Point tamanio_ventana) {
    return SDL2pp::Rect(
        (tamanio_ventana.x - tamanio.x) / 2,
        (tamanio_ventana.y - tamanio.y) / 2,
        tamanio.x, tamanio.y);
}

void MenuSettings::actualizar_menu(
    SDL2pp::Point tamanio_ventana, std::optional<SDL2pp::Point> clic)
{
    if (!clic) return;
    const SDL2pp::Point relativo = *clic - rectangulo_menu(tamanio_ventana).GetTopLeft();
    for (const Setting& setting: settings) {
        if (!SDL2pp::Rect(setting.posicion, setting.tamanio).Contains(relativo)) {
            continue;
        }
        if (setting.nombre == "salir") {
            // TODO: salir
            return;
        }
    }
}

void MenuSettings::dibujar_menu() {
    const SDL2pp::Rect menu = rectangulo_menu(renderer.GetOutputSize());
    renderer.Copy(textura_menu, SDL2pp::NullOpt, menu);

    for (const Setting& setting: settings) {
        renderer.Copy(textura_setting, SDL2pp::NullOpt,
            SDL2pp::Rect(menu.GetTopLeft() + setting.posicion, setting.tamanio));
    }
}

void MenuSettings::dibujar_icono() {
    renderer.Copy(textura_icono, SDL2pp::NullOpt, SDL2pp::Rect(0, 0, 16, 16));
}
