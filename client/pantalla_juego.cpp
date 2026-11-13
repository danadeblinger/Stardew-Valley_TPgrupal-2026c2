#include "pantalla_juego.h"

#include <algorithm>
#include <stdexcept>

PantallaJuego::PantallaJuego(SDL2pp::Renderer& renderizador):
        Pantalla(renderizador),
        farmhouse(renderizador, "client/Assets/Farm/Environment/Tilesets_Farmhouse.png"),
        furniture(renderizador, "client/Assets/Farm/Environment/Tilesets_Furniture.png"),
        townInteriors(renderizador,
                      "client/Assets/Market/World/StradewValley/Tilesets_Town_Interiors.png"),
        farmer(renderizador,
            "client/Assets/Characters/StardewValley/StardewValley_Character_Farmer Base.png"),
        textura_pico(renderizador, "client/Assets/Misc/pickaxe.png"),
        textura_espada(renderizador, "client/Assets/Misc/sword.png"),
        textura_pala(renderizador, "client/Assets/Misc/shovel.png"),
        textura_misc(renderizador, "client/Assets/Misc/town.png"),
        enemigos(renderizador) {}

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

void PantallaJuego::dibujar() {
    // PARED
    for (int y = 0; y < 128; y += 32) {
        for (int x = 0; x < 800; x += 32) {
            renderizador.Copy(townInteriors, SDL2pp::Rect(64, 1280, 32, 32),
                              SDL2pp::Rect(x, y, 32, 32));
        }
    }

    // PISO DE MADERA
    for (int y = 128; y < 512; y += 32) {
        for (int x = 0; x < 800; x += 32) {
            renderizador.Copy(townInteriors, SDL2pp::Rect(0, 1584, 32, 32),
                              SDL2pp::Rect(x, y, 32, 32));
        }
    }

    // Otra manera de visualizar la pared y piso que cree para saber donde nos chocamos es
    // ocultar el codigo de arriba de PARED Y PISO MADERA Y poner
    // dibujar_terreno()
    // dibujar_obstaculos()

    // JUGADORES
    for (const JugadorDTO& jugador: jugadores) {
        const int x = static_cast<int>((jugador.x + 6) * ESCALA_MUNDO) - 16;   // centro del hitbox
        const int y = static_cast<int>((jugador.y + 14) * ESCALA_MUNDO) - 64;  // pies abajo
        renderizador.Copy(farmer, SDL2pp::Rect(0, 0, 16, 32), SDL2pp::Rect(x, y, 32, 64));
    }

    // BARRAS DE VIDA Y ENERGIA (solo del jugador local)
    for (const JugadorDTO& jugador: jugadores) {
        if (jugador.id != id_jugador_local) {
            continue;
        }
        const int ancho_max = 150;
        // 100 es la vida/energia inicial; la constante va a comun cuando pase al toml
        const int ancho_vida = std::min(ancho_max, jugador.vida * ancho_max / 100);
        const int ancho_energia = std::min(ancho_max, jugador.energia * ancho_max / 100);
        renderizador.SetDrawColor(SDL2pp::Color(200, 30, 30, 255));
        renderizador.FillRect(SDL2pp::Rect(10, 10, ancho_vida, 12));
        renderizador.SetDrawColor(SDL2pp::Color(230, 200, 30, 255));
        renderizador.FillRect(SDL2pp::Rect(10, 26, ancho_energia, 12));
    }

    enemigos.dibujar();
    dibujar_proyectiles();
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

void PantallaJuego::establecer_mapa(const MapaDatosDTO& nuevo) { mapa = nuevo; }

void PantallaJuego::actualizar_inventario(const InventarioDTO& inventario) {
    inventario_local = inventario;
}

void PantallaJuego::establecer_mapa(const MapaDatosDTO& nuevo) { mapa = nuevo; }

/*
void PantallaJuego::seleccionar_slot(int slot) {
    if (slot >= 0 && slot < 9) {
        slot_seleccionado = slot;
    }
}

// colores hasta usar los sprites del tile set
SDL2pp::Color PantallaJuego::color_de(TipoTerreno terreno) const {
    switch (terreno) {
        case TipoTerreno::PASTO_1:
            return SDL2pp::Color(96, 170, 80, 255);
        case TipoTerreno::PASTO_2:
            return SDL2pp::Color(84, 155, 70, 255);
        case TipoTerreno::PISO_ADOQUIN:
            return SDL2pp::Color(150, 150, 150, 255);
        case TipoTerreno::AGUA:
            return SDL2pp::Color(60, 110, 200, 255);
        case TipoTerreno::TIERRA_CULTIVO:
            return SDL2pp::Color(110, 70, 40, 255);
        case TipoTerreno::TIERRA:
            return SDL2pp::Color(160, 120, 80, 255);
        case TipoTerreno::PISO_CAVERNA:
            return SDL2pp::Color(90, 90, 100, 255);
        case TipoTerreno::PISO_MADERA:
            return SDL2pp::Color(170, 120, 70, 255);
        case TipoTerreno::PARED_CABANIA:
            return SDL2pp::Color(120, 80, 50, 255);
        case TipoTerreno::PARED_CAVERNA:
            return SDL2pp::Color(60, 60, 70, 255);
        case TipoTerreno::PARED:
            return SDL2pp::Color(100, 100, 100, 255);
        default:
            throw std::invalid_argument("Terreno desconocido");
    }
}

void PantallaJuego::dibujar_terreno() {
    const int lado = TAMANIO_TILE * ESCALA_MUNDO;
    for (int ty = 0; ty < mapa.alto_tiles; ++ty) {
        for (int tx = 0; tx < mapa.ancho_tiles; ++tx) {
            const TipoTerreno terreno =
                    mapa.terreno[static_cast<std::size_t>(ty) * mapa.ancho_tiles + tx];
            renderizador.SetDrawColor(color_de(terreno));
            renderizador.FillRect(SDL2pp::Rect(tx * lado, ty * lado, lado, lado));
        }
    }
}

void PantallaJuego::dibujar_obstaculos() {
    for (const ObjetoMapaDTO& objeto: mapa.objetos) {
        switch (objeto.tipo) {
            case TipoObstaculo::ROCA:
                renderizador.SetDrawColor(SDL2pp::Color(130, 130, 130, 255));
                break;
            case TipoObstaculo::ARBOL:
                renderizador.SetDrawColor(SDL2pp::Color(30, 100, 40, 255));
                break;
            case TipoObstaculo::CABANIA:
                renderizador.SetDrawColor(SDL2pp::Color(140, 90, 50, 255));
                break;
            default:
                throw std::invalid_argument("Obstaculo desconocido");
        }
        renderizador.FillRect(SDL2pp::Rect(static_cast<int>(objeto.x * ESCALA_MUNDO),
            static_cast<int>(objeto.y * ESCALA_MUNDO),
            static_cast<int>(objeto.ancho * ESCALA_MUNDO),
            static_cast<int>(objeto.alto * ESCALA_MUNDO)));
    }
}*/
}

void PantallaJuego::dibujar_jugadores() {
    for (const JugadorDTO& jugador: jugadores) {
        dibujar_jugador(jugador);
    }
}

void PantallaJuego::dibujar_jugador(const JugadorDTO& jugador) {
    // el hitbox del servidor es de 12x14 se centra en x
    const int x = static_cast<int>((jugador.x + 6) * ESCALA_MUNDO) - 16;
    const int y = static_cast<int>((jugador.y + 14) * ESCALA_MUNDO) - 64;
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

void PantallaJuego::dibujar_proyectiles() {
    for (const ProyectilDTO& proyectil: proyectiles) {
        renderizador.SetDrawColor(proyectil.tipo == TipoLlama::AZUL ?
            SDL2pp::Color(60, 120, 255, 255) :
            SDL2pp::Color(60, 220, 90, 255));
        renderizador.FillRect(SDL2pp::Rect(static_cast<int>(proyectil.x * ESCALA_MUNDO),
            static_cast<int>(proyectil.y * ESCALA_MUNDO), 14, 14));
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
/*
void PantallaJuego::dibujar() {
    dibujar_terreno();
    dibujar_obstaculos();
    dibujar_jugadores();
    enemigos.dibujar();
    dibujar_proyectiles();
    dibujar_barras();
    dibujar_inventario();
}
*/
