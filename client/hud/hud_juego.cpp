#include "hud_juego.h"

#include <algorithm>

#include "common/common_constantes.h"

HudJuego::HudJuego(SDL2pp::Renderer& renderizador, IconosObjetos& iconos,
                   ContadorCantidades& contador_cantidades):
        renderizador(renderizador),
        iconos(iconos),
        contador_cantidades(contador_cantidades),
        icono_vida(renderizador, RUTA_ICONO_VIDA),
        icono_energia(renderizador, RUTA_ICONO_ENERGIA),
        textura_reloj_arena(renderizador, RUTA_RELOJ_ARENA),
        hud_oro(renderizador),
        hud_reloj(renderizador),
        fuente_estado(RUTA_FUENTE, HUD_ESTADO_TAMANIO_FUENTE),
        texto_vida_grave(renderizador,
                         fuente_estado.RenderUTF8_Blended(TEXTO_VIDA_GRAVE, COLOR_CHAT_ERROR)) {}

int HudJuego::calcular_ancho_barra(std::uint16_t actual, std::uint16_t maximo) const {
    if (maximo == 0) {
        return 0;
    }
    return std::min(ANCHO_BARRA_MAXIMA, actual * ANCHO_BARRA_MAXIMA / maximo);
}

void HudJuego::dibujar_barras_estado(const std::vector<JugadorDTO>& jugadores,
                                     std::uint32_t id_jugador_local) {
    for (const JugadorDTO& jugador: jugadores) {
        if (jugador.id != id_jugador_local) {
            continue;
        }

        const int ancho_vida = calcular_ancho_barra(jugador.vida, jugador.vida_maxima);
        const int ancho_energia = calcular_ancho_barra(jugador.energia, jugador.energia_maxima);

        const SDL2pp::Color color_vida =
                jugador.esta_grave ? COLOR_BARRA_VIDA_GRAVE : COLOR_BARRA_VIDA;
        renderizador.SetDrawColor(color_vida);
        renderizador.FillRect(SDL2pp::Rect(BARRA_X, BARRA_VIDA_Y, ancho_vida, BARRA_ALTO));

        // cuando el server nos dice que esta grave, escribimos al lado la reduccion de daño del
        // ataque
        if (jugador.esta_grave) {
            const SDL2pp::Point tam = texto_vida_grave.GetSize();
            renderizador.Copy(texto_vida_grave, SDL2pp::NullOpt,
                              SDL2pp::Rect(BARRA_X + ANCHO_BARRA_MAXIMA + BARRA_ICONO_SEPARACION,
                                           BARRA_VIDA_Y, tam.x, tam.y));
        }

        renderizador.SetDrawColor(COLOR_BARRA_ENERGIA);
        renderizador.FillRect(SDL2pp::Rect(BARRA_X, BARRA_ENERGIA_Y, ancho_energia, BARRA_ALTO));

        renderizador.Copy(icono_vida, SDL2pp::NullOpt,
                          SDL2pp::Rect(BARRA_ICONO_X, BARRA_VIDA_Y, BARRA_ALTO, BARRA_ALTO));
        renderizador.Copy(icono_energia, SDL2pp::NullOpt,
                          SDL2pp::Rect(BARRA_ICONO_X, BARRA_ENERGIA_Y, BARRA_ALTO, BARRA_ALTO));

        hud_oro.dibujar(jugador.oro);
        break;
    }
}

void HudJuego::dibujar_barra_inventario(const InventarioDTO& inventario, int slot_seleccionado) {
    const int cantidad_slots = INVENTARIO_JUGADOR_CAPACIDAD;
    const int ancho_barra = cantidad_slots * INVENTARIO_TAMANIO_CASILLERO +
                            (cantidad_slots - 1) * INVENTARIO_SEPARACION;

    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const int inicio_x = (ventana.x - ancho_barra) / 2;
    const int inicio_y = ventana.y - INVENTARIO_TAMANIO_CASILLERO - 2 * INVENTARIO_MARGEN;

    const SDL2pp::Rect fondo(inicio_x - INVENTARIO_MARGEN, inicio_y - INVENTARIO_MARGEN,
                             ancho_barra + INVENTARIO_MARGEN * 2,
                             INVENTARIO_TAMANIO_CASILLERO + INVENTARIO_MARGEN * 2);

    renderizador.SetDrawColor(COLOR_MADERA_OSCURA);
    renderizador.FillRect(fondo);
    renderizador.SetDrawColor(COLOR_MADERA_CLARA);
    renderizador.DrawRect(fondo);

    for (int i = 0; i < cantidad_slots; i++) {
        const int x = inicio_x + i * (INVENTARIO_TAMANIO_CASILLERO + INVENTARIO_SEPARACION);
        const SDL2pp::Rect slot(x, inicio_y, INVENTARIO_TAMANIO_CASILLERO,
                                INVENTARIO_TAMANIO_CASILLERO);

        renderizador.SetDrawColor(COLOR_CASILLERO);
        renderizador.FillRect(slot);

        if (i == slot_seleccionado) {
            renderizador.SetDrawColor(COLOR_CASILLERO_SELECCIONADO);
        } else {
            renderizador.SetDrawColor(COLOR_MADERA_OSCURA);
        }

        renderizador.DrawRect(slot);

        if (static_cast<std::size_t>(i) >= inventario.casilleros.size()) {
            continue;
        }

        const CasilleroDTO& casillero = inventario.casilleros[i];
        if (casillero.esta_vacio) {
            continue;
        }

        const SDL2pp::Rect destino(x + INVENTARIO_RELLENO_ICONO,
                                   inicio_y + INVENTARIO_RELLENO_ICONO, INVENTARIO_LADO_ICONO,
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
                    x + INVENTARIO_TAMANIO_CASILLERO - INVENTARIO_MARGEN_CONTADOR,
                    inicio_y + INVENTARIO_TAMANIO_CASILLERO - INVENTARIO_MARGEN_CONTADOR);
        }
    }
}

// cuando termina el día, se oscurece el mapa de fondo y se ubica un reloj de arena
void HudJuego::dibujar_overlay_fin_dia(GestorPaneles& paneles) {
    if (!paneles.esta_en_fin_de_dia()) {
        return;
    }
    const SDL2pp::Point ventana = renderizador.GetOutputSize();

    renderizador.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderizador.SetDrawColor(
            SDL2pp::Color(COLOR_NEGRO.r, COLOR_NEGRO.g, COLOR_NEGRO.b, ALPHA_PANTALLA_FIN_DIA));
    renderizador.FillRect(SDL2pp::Rect(0, 0, ventana.x, ventana.y));
    renderizador.SetDrawBlendMode(SDL_BLENDMODE_NONE);

    const SDL2pp::Point icono = textura_reloj_arena.GetSize();
    const int ancho_icono = icono.x * ESCALA_ICONO_RELOJ_ARENA;
    const int alto_icono = icono.y * ESCALA_ICONO_RELOJ_ARENA;

    renderizador.Copy(textura_reloj_arena, SDL2pp::NullOpt,
                      SDL2pp::Rect((ventana.x - ancho_icono) / 2, (ventana.y - alto_icono) / 2,
                                   ancho_icono, alto_icono));

    paneles.dibujar_fin_de_dia_sobre_overlay();
}

void HudJuego::dibujar(const std::vector<JugadorDTO>& jugadores, std::uint32_t id_jugador_local,
                       const InventarioDTO& inventario, int slot_seleccionado, std::uint32_t dia,
                       std::uint8_t hora, std::uint8_t minuto, GestorPaneles& paneles) {

    dibujar_barras_estado(jugadores, id_jugador_local);
    dibujar_barra_inventario(inventario, slot_seleccionado);

    if (dia != 0) {
        hud_reloj.dibujar(dia, hora, minuto);
    }

    dibujar_overlay_fin_dia(paneles);
}
