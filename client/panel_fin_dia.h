#ifndef PANEL_FIN_DIA_H
#define PANEL_FIN_DIA_H

#include <optional>
#include <string>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "common/common_mensajes.h"

class PanelFinDia {
private:
    static constexpr int TAMANIO_FUENTE = 22;
    static constexpr int ANCHO_MAXIMO_TEXTO = 600;
    static constexpr int ANCHO_BOTON = 140;
    static constexpr int ALTO_BOTON = 48;
    static constexpr int DISTANCIA_AL_CENTRO = 80;  // separacion respecto al reloj de arena

    SDL2pp::Renderer& renderizador;
    SDL2pp::Font fuente;
    SDL2pp::Texture texto_ok;
    SDL2pp::Texture texto_espera;
    std::optional<SDL2pp::Texture> texto_motivo;
    bool visible;
    bool confirmado;

    SDL2pp::Texture crear_texto(const std::string& contenido);
    std::vector<std::string> cortar_en_lineas(const std::string& contenido) const;
    SDL2pp::Rect rect_boton() const;
    void dibujar_centrado(SDL2pp::Texture& textura, int centro_x, int centro_y);

public:
    explicit PanelFinDia(SDL2pp::Renderer& renderizador);
    PanelFinDia(const PanelFinDia&) = delete;
    PanelFinDia& operator=(const PanelFinDia&) = delete;

    void mostrar(const std::string& motivo);
    void ocultar();
    std::optional<AccionCliente> procesar_evento(const SDL_Event& evento);
    void dibujar();
};

#endif
