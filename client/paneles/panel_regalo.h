#ifndef PANEL_REGALO_H
#define PANEL_REGALO_H

#include <optional>
#include <string>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "client/sprites/base/iconos_objetos.h"
#include "common/common_mensajes.h"

// Muestra: <nombre> te ofrece un regalo, con el icono del objeto y dos botones
// No bloquea el resto, solo reacciona a sus botones y a las teclas Y o N
class PanelRegalo {
private:
    SDL2pp::Renderer& renderizador;
    IconosObjetos& iconos;
    SDL2pp::Font fuente;
    SDL2pp::Texture icono_aceptar;
    SDL2pp::Texture icono_rechazar;
    std::optional<RegaloRecibidoMensaje> regalo;
    std::optional<SDL2pp::Texture> texto_titulo;
    std::optional<SDL2pp::Texture> texto_cantidad;

    SDL2pp::Rect rect_panel() const;
    SDL2pp::Rect rect_aceptar() const;
    SDL2pp::Rect rect_rechazar() const;
    std::optional<AccionCliente> responder(bool aceptado);
    
    void dibujar_centrado(SDL2pp::Texture& textura, int centro_x, int y);
    void dibujar_objeto(const SDL2pp::Rect& panel);
    void dibujar_botones();

public:
    PanelRegalo(SDL2pp::Renderer& renderizador, IconosObjetos& iconos);
    
    PanelRegalo(const PanelRegalo&) = delete;
    PanelRegalo& operator=(const PanelRegalo&) = delete;

    void mostrar(const RegaloRecibidoMensaje& nuevo, const std::string& nombre_emisor);
    void ocultar();
    void dibujar();

    std::optional<AccionCliente> procesar_evento(const SDL_Event& evento);
};

#endif
