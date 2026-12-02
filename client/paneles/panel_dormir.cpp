#include "panel_dormir.h"

#include "common/common_constantes.h"

PanelDormir::PanelDormir(SDL2pp::Renderer& renderizador):
        renderizador(renderizador),
        fuente(RUTA_FUENTE, DORMIR_TAMANIO_FUENTE),
        texto_titulo(renderizador, fuente.RenderUTF8_Blended(DORMIR_TEXTO_TITULO, COLOR_BLANCO)),
        icono_aceptar(renderizador, RUTA_ICONO_ACEPTAR),
        icono_rechazar(renderizador, RUTA_ICONO_RECHAZAR),
        visible(false) {}

void PanelDormir::mostrar() { visible = true; }

void PanelDormir::ocultar() { visible = false; }

bool PanelDormir::esta_visible() const { return visible; }

SDL2pp::Rect PanelDormir::rect_panel() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    return SDL2pp::Rect((ventana.x - DORMIR_ANCHO_PANEL) / 2, DORMIR_MARGEN_SUPERIOR,
                        DORMIR_ANCHO_PANEL, DORMIR_ALTO_PANEL);
}

SDL2pp::Rect PanelDormir::rect_aceptar() const {
    const SDL2pp::Rect panel = rect_panel();
    const int centro_x = panel.x + panel.w / 2;
    return SDL2pp::Rect(centro_x - DORMIR_SEPARACION_BOTONES / 2 - DORMIR_LADO_BOTON,
                        panel.y + panel.h - DORMIR_RELLENO - DORMIR_LADO_BOTON, DORMIR_LADO_BOTON,
                        DORMIR_LADO_BOTON);
}

SDL2pp::Rect PanelDormir::rect_rechazar() const {
    const SDL2pp::Rect panel = rect_panel();
    const int centro_x = panel.x + panel.w / 2;

    return SDL2pp::Rect(centro_x + DORMIR_SEPARACION_BOTONES / 2,
                        panel.y + panel.h - DORMIR_RELLENO - DORMIR_LADO_BOTON, DORMIR_LADO_BOTON,
                        DORMIR_LADO_BOTON);
}

std::optional<AccionCliente> PanelDormir::aceptar() {
    ocultar();
    return AccionCliente{DormirMensaje{}};
}

std::optional<AccionCliente> PanelDormir::procesar_evento(const SDL_Event& evento) {
    if (!visible) {
        return std::nullopt;
    }

    if (evento.type == SDL_KEYDOWN && !evento.key.repeat) {
        switch (evento.key.keysym.sym) {
            case SDLK_y:
                return aceptar();
            case SDLK_n:
            case SDLK_ESCAPE:
                ocultar();
                return std::nullopt;
            default:
                return std::nullopt;
        }
    }

    if (evento.type != SDL_MOUSEBUTTONDOWN || evento.button.button != SDL_BUTTON_LEFT) {
        return std::nullopt;
    }

    const SDL2pp::Point clic(evento.button.x, evento.button.y);

    if (rect_aceptar().Contains(clic)) {
        return aceptar();
    }

    if (rect_rechazar().Contains(clic)) {
        ocultar();
    }
    return std::nullopt;
}

void PanelDormir::dibujar() {
    if (!visible) {
        return;
    }

    const SDL2pp::Rect panel = rect_panel();

    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(
            SDL2pp::Color(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b, ALPHA_FONDO_DORMIR));
    renderizador.FillRect(panel);
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA);
    renderizador.DrawRect(panel);

    const SDL2pp::Point tamanio = texto_titulo.GetSize();
    renderizador.Copy(texto_titulo, SDL2pp::NullOpt,

                      SDL2pp::Rect(panel.x + (panel.w - tamanio.x) / 2, panel.y + DORMIR_RELLENO,
                                   tamanio.x, tamanio.y));

    renderizador.Copy(icono_aceptar, SDL2pp::NullOpt, rect_aceptar());
    renderizador.Copy(icono_rechazar, SDL2pp::NullOpt, rect_rechazar());
}
