#include "panel_cofre.h"

#include <cstdint>

#include "common/common_constantes.h"

PanelCofre::PanelCofre(SDL2pp::Renderer& renderizador, IconosObjetos& iconos,
                       ContadorCantidades& contador_cantidades):
        renderizador(renderizador),
        iconos(iconos),
        contador_cantidades(contador_cantidades),
        fuente(RUTA_FUENTE, COFRE_TAMANIO_FUENTE),
        texto_titulo(renderizador,
                     fuente.RenderUTF8_Blended(COFRE_TITULO_PANEL, SDL2pp::Color(COLOR_BLANCO))) {}

bool PanelCofre::esta_visible() const { return cofre_abierto.has_value(); }

void PanelCofre::mostrar(const CofreDTO& cofre) { cofre_abierto = cofre; }

void PanelCofre::ocultar() { cofre_abierto.reset(); }

SDL2pp::Rect PanelCofre::rect_panel() const {
    const int ancho_grilla = COFRE_COLUMNAS * INVENTARIO_TAMANIO_CASILLERO +
                             (COFRE_COLUMNAS - 1) * INVENTARIO_SEPARACION;
    const int alto_grilla =
            COFRE_FILAS * INVENTARIO_TAMANIO_CASILLERO + (COFRE_FILAS - 1) * INVENTARIO_SEPARACION;
    const int ancho = ancho_grilla + INVENTARIO_MARGEN * 2;
    const int alto = alto_grilla + INVENTARIO_MARGEN * 2 + COFRE_MARGEN_TITULO;
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    return SDL2pp::Rect((ventana.x - ancho) / 2, (ventana.y - alto) / 2 - 30, ancho, alto);
}

SDL2pp::Rect PanelCofre::rect_slot_cofre(int indice) const {
    const SDL2pp::Rect panel = rect_panel();
    const int fila = indice / COFRE_COLUMNAS;
    const int columna = indice % COFRE_COLUMNAS;

    const int x = panel.x + INVENTARIO_MARGEN +
                  columna * (INVENTARIO_TAMANIO_CASILLERO + INVENTARIO_SEPARACION);

    const int y = panel.y + COFRE_MARGEN_TITULO + INVENTARIO_MARGEN +
                  fila * (INVENTARIO_TAMANIO_CASILLERO + INVENTARIO_SEPARACION);

    return SDL2pp::Rect(x, y, INVENTARIO_TAMANIO_CASILLERO, INVENTARIO_TAMANIO_CASILLERO);
}

SDL2pp::Rect PanelCofre::rect_slot_inventario_inferior(int indice) const {
    const int cantidad_slots = INVENTARIO_JUGADOR_CAPACIDAD;
    const int ancho_barra = cantidad_slots * INVENTARIO_TAMANIO_CASILLERO +
                            (cantidad_slots - 1) * INVENTARIO_SEPARACION;
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const int inicio_x = (ventana.x - ancho_barra) / 2;
    const int inicio_y = ventana.y - INVENTARIO_TAMANIO_CASILLERO - 2 * INVENTARIO_MARGEN;
    const int x = inicio_x + indice * (INVENTARIO_TAMANIO_CASILLERO + INVENTARIO_SEPARACION);
    return SDL2pp::Rect(x, inicio_y, INVENTARIO_TAMANIO_CASILLERO, INVENTARIO_TAMANIO_CASILLERO);
}

SDL2pp::Rect PanelCofre::rect_boton_cerrar() const {
    const SDL2pp::Rect panel = rect_panel();
    const int lado = COFRE_MARGEN_TITULO - 6;
    return SDL2pp::Rect(panel.x + panel.w - lado - 4, panel.y + 4, lado, lado);
}

// calcula a que indice de casillero del cofre corresponden las coords.
std::optional<int> PanelCofre::slot_cofre_en(int x, int y) const {
    const SDL2pp::Point punto(x, y);
    for (int i = 0; i < INVENTARIO_COFRE_CAPACIDAD; ++i) {
        if (rect_slot_cofre(i).Contains(punto)) {
            return i;
        }
    }
    return std::nullopt;
}

std::optional<int> PanelCofre::slot_inventario_en(int x, int y) const {
    const SDL2pp::Point punto(x, y);
    for (int i = 0; i < INVENTARIO_JUGADOR_CAPACIDAD; ++i) {
        if (rect_slot_inventario_inferior(i).Contains(punto)) {
            return i;
        }
    }
    return std::nullopt;
}

std::optional<AccionCliente> PanelCofre::procesar_evento(const SDL_Event& evento,
                                                         const InventarioDTO& inventario_jugador) {
    if (!cofre_abierto.has_value()) {
        return std::nullopt;
    }
    if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_ESCAPE) {
        ocultar();
        return std::nullopt;
    }
    if (evento.type != SDL_MOUSEBUTTONDOWN) {
        return std::nullopt;
    }
    if (evento.button.button != SDL_BUTTON_LEFT && evento.button.button != SDL_BUTTON_RIGHT) {
        return std::nullopt;
    }

    // guardo las coord de donde se clickeo
    const int mx = evento.button.x;
    const int my = evento.button.y;

    if (evento.button.button == SDL_BUTTON_LEFT &&
        rect_boton_cerrar().Contains(SDL2pp::Point(mx, my))) {
        ocultar();
        return std::nullopt;
    }

    const bool mover_todo = (evento.button.button == SDL_BUTTON_RIGHT);

    // retirar item
    if (const std::optional<int> slot_c = slot_cofre_en(mx, my)) {
        if (static_cast<std::size_t>(*slot_c) < cofre_abierto->inventario.casilleros.size()) {
            const CasilleroDTO& c = cofre_abierto->inventario.casilleros[*slot_c];
            if (!c.esta_vacio && c.cantidad > 0) {
                const std::uint8_t cant = mover_todo ? c.cantidad : 1;
                return RetirarDeCofreMensaje{cofre_abierto->id, static_cast<std::uint8_t>(*slot_c),
                                             cant};
            }
        }
        return std::nullopt;
    }

    // poner item
    if (const std::optional<int> slot_j = slot_inventario_en(mx, my)) {
        if (static_cast<std::size_t>(*slot_j) < inventario_jugador.casilleros.size()) {
            const CasilleroDTO& c = inventario_jugador.casilleros[*slot_j];
            if (!c.esta_vacio && c.cantidad > 0) {
                const std::uint8_t cant = mover_todo ? c.cantidad : 1;
                return DepositarEnCofreMensaje{cofre_abierto->id,
                                               static_cast<std::uint8_t>(*slot_j), cant};
            }
        }
        return std::nullopt;
    }

    if (!rect_panel().Contains(SDL2pp::Point(mx, my))) {
        ocultar();
    }
    return std::nullopt;
}

void PanelCofre::dibujar() {
    if (!cofre_abierto.has_value()) {
        return;
    }

    const SDL2pp::Rect panel = rect_panel();

    renderizador.SetDrawColor(COLOR_MADERA_OSCURA);
    renderizador.FillRect(panel);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA);
    renderizador.DrawRect(panel);

    const SDL2pp::Point tam_titulo = texto_titulo.GetSize();
    renderizador.Copy(texto_titulo, SDL2pp::NullOpt,
                      SDL2pp::Rect(panel.x + INVENTARIO_MARGEN,
                                   panel.y + (COFRE_MARGEN_TITULO - tam_titulo.y) / 2 + 4,
                                   tam_titulo.x, tam_titulo.y));

    const SDL2pp::Rect btn_cerrar = rect_boton_cerrar();
    renderizador.SetDrawColor(COLOR_BARRA_VIDA);
    renderizador.FillRect(btn_cerrar);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA);
    renderizador.DrawRect(btn_cerrar);
    renderizador.DrawLine(btn_cerrar.x + 4, btn_cerrar.y + 4, btn_cerrar.x + btn_cerrar.w - 4,
                          btn_cerrar.y + btn_cerrar.h - 4);
    renderizador.DrawLine(btn_cerrar.x + btn_cerrar.w - 4, btn_cerrar.y + 4, btn_cerrar.x + 4,
                          btn_cerrar.y + btn_cerrar.h - 4);

    for (int i = 0; i < INVENTARIO_COFRE_CAPACIDAD; ++i) {
        const SDL2pp::Rect slot = rect_slot_cofre(i);
        renderizador.SetDrawColor(COLOR_CASILLERO);
        renderizador.FillRect(slot);
        renderizador.SetDrawColor(COLOR_MADERA_OSCURA);
        renderizador.DrawRect(slot);

        if (static_cast<std::size_t>(i) >= cofre_abierto->inventario.casilleros.size()) {
            continue;
        }
        const CasilleroDTO& casillero = cofre_abierto->inventario.casilleros[i];
        if (casillero.esta_vacio) {
            continue;
        }

        const SDL2pp::Rect destino(slot.x + INVENTARIO_RELLENO_ICONO,
                                   slot.y + INVENTARIO_RELLENO_ICONO, INVENTARIO_LADO_ICONO,
                                   INVENTARIO_LADO_ICONO);
        switch (casillero.objeto) {
            case TipoObjeto::FRUTILLA:
            case TipoObjeto::CEBOLLA_VERDEO:
            case TipoObjeto::PAPA:
            case TipoObjeto::CALABAZA:
                iconos.dibujar_cosecha(casillero.objeto, destino, casillero.calidad);
                break;
            default:
                iconos.dibujar(casillero.objeto, destino);
                break;
        }

        if (casillero.cantidad > 1) {
            contador_cantidades.dibujar(
                    casillero.cantidad,
                    slot.x + INVENTARIO_TAMANIO_CASILLERO - INVENTARIO_MARGEN_CONTADOR,
                    slot.y + INVENTARIO_TAMANIO_CASILLERO - INVENTARIO_MARGEN_CONTADOR);
        }
    }
}
