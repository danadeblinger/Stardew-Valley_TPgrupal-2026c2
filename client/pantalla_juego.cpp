#include "pantalla_juego.h"

#include <algorithm>
#include <stdexcept>

PantallaJuego::PantallaJuego(SDL2pp::Renderer& renderizador):
        Pantalla(renderizador),
        farmer(renderizador,
            "client/Assets/Characters/StardewValley/StardewValley_Character_Farmer Base.png"),
        textura_pico(renderizador, "client/Assets/Misc/pickaxe.png"),
        textura_espada(renderizador, "client/Assets/Misc/sword.png"),
        textura_pala(renderizador, "client/Assets/Misc/shovel.png"),
        textura_misc(renderizador, "client/Assets/Misc/town.png"),
        enemigos(renderizador),
        renderizador_mapa(renderizador) {}

// La camara centra al jugador local en la ventana sin salirse del mapa
SDL2pp::Point PantallaJuego::calcular_camara() const {
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const SDL2pp::Point mundo = renderizador_mapa.tamanio_en_pixeles();
    SDL2pp::Point camara(0, 0);

    for (const JugadorDTO& jugador: jugadores) {
        if (jugador.id == id_jugador_local) {
            // el hitbox del servidor es de 12x14 asi que el centro esta en (x + 6, y + 7)
            camara.x = static_cast<int>((jugador.x + 6) * ESCALA_MUNDO) - ventana.x / 2;
            camara.y = static_cast<int>((jugador.y + 7) * ESCALA_MUNDO) - ventana.y / 2;
        }
    }
    camara.x = std::clamp(camara.x, 0, std::max(0, mundo.x - ventana.x));
    camara.y = std::clamp(camara.y, 0, std::max(0, mundo.y - ventana.y));
    return camara;
}


TipoPantalla PantallaJuego::manejar_evento(const SDL_Event& evento) {
    if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_ESCAPE) {
        return TipoPantalla::TITULO;
    }
    return TipoPantalla::JUEGO;
}

void PantallaJuego::actualizar() { enemigos.avanzar(SEGUNDOS_POR_FRAME); }

void PantallaJuego::actualizar_jugadores(const std::vector<JugadorDTO>& nuevos_jugadores,
    std::uint32_t id_local) {
    jugadores = nuevos_jugadores;
    id_jugador_local = id_local;
}

void PantallaJuego::actualizar_enemigos(const std::vector<EnemigoDTO>& nuevos) {
    enemigos.sincronizar(nuevos);
}

void PantallaJuego::actualizar_proyectiles(const std::vector<ProyectilDTO>& nuevos) {
    proyectiles = nuevos;
}

void PantallaJuego::registrar_accion(const AccionRealizadaMensaje& accion) {
    enemigos.reaccionar(accion.id, accion.accion);
}

void PantallaJuego::establecer_mapa(const MapaDatosDTO& nuevo) {
    renderizador_mapa.establecer_mapa(nuevo);
}

void PantallaJuego::actualizar_inventario(const InventarioDTO& inventario) {
    inventario_local = inventario;
}

void PantallaJuego::seleccionar_slot(int slot) {
    if (slot >= 0 && slot < 9) {
        slot_seleccionado = slot;
    }
}

void PantallaJuego::dibujar_jugadores(const SDL2pp::Point& camara) {
    for (const JugadorDTO& jugador: jugadores) {
        dibujar_jugador(jugador, camara);
    }
}

void PantallaJuego::dibujar_jugador(const JugadorDTO& jugador, const SDL2pp::Point& camara) {
    const int x = static_cast<int>((jugador.x + 6) * ESCALA_MUNDO) - 16 - camara.x;
    const int y = static_cast<int>((jugador.y + 14) * ESCALA_MUNDO) - 64 - camara.y;
    renderizador.Copy(farmer, SDL2pp::Rect(0, 0, 16, 32), SDL2pp::Rect(x, y, 32, 64));

    if (jugador.id != id_jugador_local ||
        static_cast<std::size_t>(slot_seleccionado) >= inventario_local.casilleros.size()) {
        return;
    }
    const CasilleroDTO& casillero = inventario_local.casilleros[slot_seleccionado];
    if (!casillero.esta_vacio) {
        dibujar_objeto(casillero.objeto, SDL2pp::Rect(x + 22, y + 26, 20, 20));
    }
}

void PantallaJuego::dibujar_proyectiles(const SDL2pp::Point& camara) {
    for (const ProyectilDTO& proyectil: proyectiles) {
        renderizador.SetDrawColor(proyectil.tipo == TipoLlama::AZUL ?
            SDL2pp::Color(60, 120, 255, 255) :
            SDL2pp::Color(60, 220, 90, 255));
        renderizador.FillRect(SDL2pp::Rect(static_cast<int>(proyectil.x * ESCALA_MUNDO) - camara.x,
            static_cast<int>(proyectil.y * ESCALA_MUNDO) - camara.y,
            14, 14));
    }
}

// Barras de vida y energia solo del jugador local
void PantallaJuego::dibujar_barras() {
    const int ancho_max = 150;
    for (const JugadorDTO& jugador: jugadores) {
        if (jugador.id != id_jugador_local) {
            continue;
        }
        const int ancho_vida = std::min(ancho_max, jugador.vida * ancho_max / VIDA_INICIAL_JUGADOR);
        const int ancho_energia =
                std::min(ancho_max, jugador.energia * ancho_max / ENERGIA_INICIAL_JUGADOR);
        renderizador.SetDrawColor(SDL2pp::Color(200, 30, 30, 255));
        renderizador.FillRect(SDL2pp::Rect(10, 10, ancho_vida, 12));
        renderizador.SetDrawColor(SDL2pp::Color(230, 200, 30, 255));
        renderizador.FillRect(SDL2pp::Rect(10, 26, ancho_energia, 12));
    }
}

void PantallaJuego::dibujar_inventario() {
    const int cantidad_slots = 9;
    const int tamanio_slot = 48;
    const int separacion = 4;
    const int margen = 8;
    const int ancho_barra = cantidad_slots * tamanio_slot + (cantidad_slots - 1) * separacion;
    const SDL2pp::Point ventana = renderizador.GetOutputSize();
    const int inicio_x = (ventana.x - ancho_barra) / 2;
    const int inicio_y = ventana.y - tamanio_slot - 2 * margen;

    const SDL2pp::Rect fondo(inicio_x - margen, inicio_y - margen, ancho_barra + margen * 2,
        tamanio_slot + margen * 2);
    renderizador.SetDrawColor(105, 65, 35, 255);
    renderizador.FillRect(fondo);
    renderizador.SetDrawColor(225, 185, 125, 255);
    renderizador.DrawRect(fondo);

    for (int i = 0; i < cantidad_slots; i++) {
        const int x = inicio_x + i * (tamanio_slot + separacion);
        const SDL2pp::Rect slot(x, inicio_y, tamanio_slot, tamanio_slot);
        renderizador.SetDrawColor(205, 157, 100, 255);
        renderizador.FillRect(slot);
        renderizador.SetDrawColor(i == slot_seleccionado ? SDL2pp::Color(255, 220, 0, 255) :
            SDL2pp::Color(105, 65, 35, 255));
        renderizador.DrawRect(slot);

        if (static_cast<std::size_t>(i) >= inventario_local.casilleros.size()) {
            continue;
        }
        const CasilleroDTO& casillero = inventario_local.casilleros[i];
        if (!casillero.esta_vacio) {
            dibujar_objeto(casillero.objeto, SDL2pp::Rect(x + 8, inicio_y + 8, 32, 32));
        }
    }
}

void PantallaJuego::dibujar_objeto(TipoObjeto objeto, const SDL2pp::Rect& destino) {
    switch (objeto) {
        case TipoObjeto::PICO:
            renderizador.Copy(textura_pico, SDL2pp::Rect(0, 0, 13, 13), destino);
            break;
        case TipoObjeto::REGADERA:
            renderizador.Copy(textura_misc, SDL2pp::Rect(672, 704, 16, 16), destino);
            break;
        case TipoObjeto::PALA:
            renderizador.Copy(textura_pala, SDL2pp::Rect(0, 0, 14, 14), destino);
            break;
        case TipoObjeto::ESPADA:
            renderizador.Copy(textura_espada, SDL2pp::Rect(0, 0, 14, 14), destino);
            break;
        default:  // todavia no hay sprite para los demas objetos
            break;
    }
}

// Orden de capas: suelo, decoracion, personajes, techos, interfaz
void PantallaJuego::dibujar() {
    const SDL2pp::Point camara = calcular_camara();
    renderizador_mapa.dibujar_suelo(camara);
    renderizador_mapa.dibujar_decoracion(camara);
    dibujar_jugadores(camara);
    enemigos.dibujar(camara);
    dibujar_proyectiles(camara);
    renderizador_mapa.dibujar_techo(camara);
    dibujar_barras();
    dibujar_inventario();
}
