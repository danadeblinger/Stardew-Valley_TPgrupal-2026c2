#include "panel_felicitaciones.h"

#include "common/common_constantes.h"

PanelFelicitaciones::PanelFelicitaciones(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        fuente_titulo(RUTA_FUENTE, FELICITACIONES_TAMANIO_TITULO),
        fuente_texto(RUTA_FUENTE, FELICITACIONES_TAMANIO_TEXTO),
        texto_titulo(renderizador, fuente_titulo.RenderUTF8_Blended(FELICITACIONES_TITULO,
                                                                    SDL2pp::Color(COLOR_DORADO))),
        texto_fin(renderizador, fuente_texto.RenderUTF8_Blended(FELICITACIONES_TEXTO,
                                                                SDL2pp::Color(COLOR_BLANCO))),
        texto_boton(renderizador, fuente_texto.RenderUTF8_Blended(FELICITACIONES_BOTON,
                                                                  SDL2pp::Color(COLOR_BLANCO))),
        visible(false) {}

void PanelFelicitaciones::mostrar() { visible = true; }

bool PanelFelicitaciones::esta_visible() const { return visible; }

SDL2pp::Rect PanelFelicitaciones::rect_boton() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    return SDL2pp::Rect(
            ventana.x / 2 - FELICITACIONES_ANCHO_BOTON / 2,
            ventana.y / 2 + FELICITACIONES_DISTANCIA_BOTON - FELICITACIONES_ALTO_BOTON / 2,
            FELICITACIONES_ANCHO_BOTON, FELICITACIONES_ALTO_BOTON);
}

bool PanelFelicitaciones::procesar_evento(const SDL_Event& evento) {
    if (!visible) {
        return false;
    }
    const bool apreto_enter = evento.type == SDL_KEYDOWN && !evento.key.repeat &&
                              evento.key.keysym.sym == SDLK_RETURN;
    const bool hizo_click = evento.type == SDL_MOUSEBUTTONDOWN &&
                            evento.button.button == SDL_BUTTON_LEFT &&
                            rect_boton().Contains(SDL2pp::Point(evento.button.x, evento.button.y));
    return apreto_enter || hizo_click;
}

void PanelFelicitaciones::dibujar_centrado(SDL2pp::Texture& textura, int centro_x, int centro_y) {
    const SDL2pp::Point tamanio = textura.GetSize();
    renderizador.Copy(
            textura, SDL2pp::NullOpt,
            SDL2pp::Rect(centro_x - tamanio.x / 2, centro_y - tamanio.y / 2, tamanio.x, tamanio.y));
}

void PanelFelicitaciones::dibujar() {
    if (!visible) {
        return;
    }
    const SDL2pp::Point ventana = renderizador.GetOutputSize();

    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(SDL2pp::Color(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b,
                                            ALPHA_PANTALLA_FELICITACIONES));
    renderizador.FillRect(SDL2pp::Rect(0, 0, ventana.x, ventana.y));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);

    const int centro_x = ventana.x / 2;
    const int centro_y = ventana.y / 2;

    dibujar_centrado(texto_titulo, centro_x, centro_y - FELICITACIONES_DISTANCIA_TITULO);
    dibujar_centrado(texto_fin, centro_x, centro_y);

    const SDL2pp::Rect boton = rect_boton();

    renderizador.SetDrawColor(COLOR_MADERA_OSCURA);
    renderizador.FillRect(boton);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA);
    renderizador.DrawRect(boton);

    dibujar_centrado(texto_boton, boton.x + boton.w / 2, boton.y + boton.h / 2);
}
