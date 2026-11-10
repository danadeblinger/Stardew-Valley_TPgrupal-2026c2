#include "pantalla_juego.h"

PantallaJuego::PantallaJuego(SDL2pp::Renderer& renderizador)
    : Pantalla(renderizador),
      farmhouse(renderizador, "client/Assets/Farm/Environment/Tilesets_Farmhouse.png"),
      furniture(renderizador, "client/Assets/Farm/Environment/Tilesets_Furniture.png"),
      farmer(renderizador, "client/Assets/Characters/StardewValley/StardewValley_Character_Farmer Base.png"),
      townInteriors(renderizador, "client/Assets/Market/World/StradewValley/Tilesets_Town_Interiors.png") {
}

TipoPantalla PantallaJuego::manejar_evento(const SDL_Event& evento) {
    if (evento.type == SDL_KEYDOWN && evento.key.keysym.sym == SDLK_ESCAPE) {
        return TipoPantalla::TITULO;
    }
    return TipoPantalla::JUEGO;
}

void PantallaJuego::actualizar_jugadores(const std::vector<JugadorDTO>& nuevos_jugadores, std::uint32_t id_local) {
    jugadores = nuevos_jugadores;
    id_jugador_local = id_local;
}

void PantallaJuego::dibujar() {

    // PARED
    for (int y = 0; y < 128; y += 32) {
        for (int x = 0; x < 800; x += 32) {
            renderizador.Copy(
                townInteriors,SDL2pp::Rect(64, 1280, 32, 32),SDL2pp::Rect(x, y, 32, 32));
        }
    }

    // PISO DE MADERA
    for (int y = 128; y < 480; y += 32) {
        for (int x = 0; x < 800; x += 32) {
            renderizador.Copy(
                townInteriors,
                SDL2pp::Rect(0, 1584, 32, 32),
                SDL2pp::Rect(x, y, 32, 32)
            );
        }
    }
    //JUGADORES
    for (const JugadorDTO& jugador : jugadores) {
        int x = static_cast<int>(jugador.x);
        int y = static_cast<int>(jugador.y);
        renderizador.Copy(farmer, SDL2pp::Rect(0, 0, 16, 32), SDL2pp::Rect(x, y, 32, 64));
    }
}
