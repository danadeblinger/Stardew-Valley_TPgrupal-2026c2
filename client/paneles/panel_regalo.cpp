#include "panel_regalo.h"

#include "common/common_constantes.h"

PanelRegalo::PanelRegalo(SDL2pp::Renderer& renderizador, IconosObjetos& iconos):
        renderizador(renderizador),
        iconos(iconos),
        fuente(RUTA_FUENTE, REGALO_TAMANIO_FUENTE),
        icono_aceptar(renderizador, RUTA_ICONO_ACEPTAR),
        icono_rechazar(renderizador, RUTA_ICONO_RECHAZAR) {}

SDL2pp::Rect PanelRegalo::rect_panel() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    return SDL2pp::Rect((ventana.x - REGALO_ANCHO_PANEL) / 2, REGALO_MARGEN_SUPERIOR,
                        REGALO_ANCHO_PANEL, REGALO_ALTO_PANEL);
}

SDL2pp::Rect PanelRegalo::rect_aceptar() const {
    const SDL2pp::Rect panel = rect_panel();
    const int centro_x = panel.x + panel.w / 2;
    return SDL2pp::Rect(centro_x - REGALO_SEPARACION_BOTONES / 2 - REGALO_LADO_BOTON,
                        panel.y + panel.h - REGALO_RELLENO - REGALO_LADO_BOTON, REGALO_LADO_BOTON,
                        REGALO_LADO_BOTON);
}

SDL2pp::Rect PanelRegalo::rect_rechazar() const {
    const SDL2pp::Rect panel = rect_panel();
    const int centro_x = panel.x + panel.w / 2;
    return SDL2pp::Rect(centro_x + REGALO_SEPARACION_BOTONES / 2,
                        panel.y + panel.h - REGALO_RELLENO - REGALO_LADO_BOTON, REGALO_LADO_BOTON,
                        REGALO_LADO_BOTON);
}

void PanelRegalo::mostrar(const RegaloRecibidoMensaje& nuevo, const std::string& nombre_emisor) {
    const SDL2pp::Color blanco = COLOR_BLANCO;
    regalo = nuevo;
    texto_titulo.emplace(renderizador,
                         fuente.RenderUTF8_Blended(nombre_emisor + REGALO_TEXTO_TITULO, blanco));
    texto_cantidad.emplace(
            renderizador,
            fuente.RenderUTF8_Blended(REGALO_PREFIJO_CANTIDAD + std::to_string(nuevo.cantidad),
                                      blanco));
}

void PanelRegalo::ocultar() {
    regalo.reset();
    texto_titulo.reset();
    texto_cantidad.reset();
}

std::optional<AccionCliente> PanelRegalo::responder(bool aceptado) {
    ResponderRegaloMensaje respuesta;
    respuesta.id_objetivo = regalo->id_origen;
    respuesta.es_aceptado = aceptado;
    ocultar();
    return AccionCliente{respuesta};
}

std::optional<AccionCliente> PanelRegalo::procesar_evento(const SDL_Event& evento) {
    if (!regalo) {
        return std::nullopt;
    }
    if (evento.type == SDL_KEYDOWN && !evento.key.repeat) {
        if (evento.key.keysym.sym == SDLK_y) {
            return responder(true);
        }
        if (evento.key.keysym.sym == SDLK_n) {
            return responder(false);
        }
        return std::nullopt;
    }
    if (evento.type != SDL_MOUSEBUTTONDOWN || evento.button.button != SDL_BUTTON_LEFT) {
        return std::nullopt;
    }
    const SDL2pp::Point clic(evento.button.x, evento.button.y);
    if (rect_aceptar().Contains(clic)) {
        return responder(true);
    }
    if (rect_rechazar().Contains(clic)) {
        return responder(false);
    }
    return std::nullopt;
}

void PanelRegalo::dibujar_centrado(SDL2pp::Texture& textura, int centro_x, int y) {
    const SDL2pp::Point tamanio = textura.GetSize();
    renderizador.Copy(textura, SDL2pp::NullOpt,
                      SDL2pp::Rect(centro_x - tamanio.x / 2, y, tamanio.x, tamanio.y));
}

void PanelRegalo::dibujar_objeto(const SDL2pp::Rect& panel) {
    const SDL2pp::Point tamanio_cantidad = texto_cantidad->GetSize();

    const int y = panel.y + 2 * REGALO_RELLENO + texto_titulo->GetSize().y;
    const int ancho_fila = REGALO_LADO_ICONO + REGALO_SEPARACION + tamanio_cantidad.x;
    const int x = panel.x + (panel.w - ancho_fila) / 2;

    iconos.dibujar(regalo->objeto, SDL2pp::Rect(x, y, REGALO_LADO_ICONO, REGALO_LADO_ICONO));

    renderizador.Copy(*texto_cantidad, SDL2pp::NullOpt,
                      SDL2pp::Rect(x + REGALO_LADO_ICONO + REGALO_SEPARACION,
                                   y + (REGALO_LADO_ICONO - tamanio_cantidad.y) / 2,
                                   tamanio_cantidad.x, tamanio_cantidad.y));
}

void PanelRegalo::dibujar_botones() {
    renderizador.Copy(icono_aceptar, SDL2pp::NullOpt, rect_aceptar());
    renderizador.Copy(icono_rechazar, SDL2pp::NullOpt, rect_rechazar());
}

void PanelRegalo::dibujar() {
    if (!regalo) {
        return;
    }

    const SDL2pp::Rect panel = rect_panel();

    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(
            SDL2pp::Color(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b, ALPHA_FONDO_REGALO));
    renderizador.FillRect(panel);
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA);
    renderizador.DrawRect(panel);

    dibujar_centrado(*texto_titulo, panel.x + panel.w / 2, panel.y + REGALO_RELLENO);
    dibujar_objeto(panel);
    dibujar_botones();
}
