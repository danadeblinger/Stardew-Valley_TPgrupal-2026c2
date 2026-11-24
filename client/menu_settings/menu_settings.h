#ifndef MENU_SETTINGS
#define MENU_SETTINGS

#include <utility>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>
#include <SDL2pp/SDLTTF.hh>

struct Setting {
    std::string nombre;
    SDL2pp::Point posicion;
    SDL2pp::Point tamanio;
};

class MenuSettings {
private:
    SDL2pp::Renderer& renderer;

    SDL2pp::Point tamanio;
    SDL2pp::Point tamanio_setting;
    std::vector<Setting> settings;

    SDL2pp::Texture textura_icono;
    SDL2pp::Texture textura_menu;
    SDL2pp::Texture textura_setting;

    SDL2pp::Rect rectangulo_menu(SDL2pp::Point tamanio_ventana);
public:
    MenuSettings(SDL2pp::Renderer& renderer);

    void actualizar_menu(
        SDL2pp::Point tamanio_ventana, std::optional<SDL2pp::Point> clic);

    void dibujar_menu();

    void dibujar_icono();
};

#endif