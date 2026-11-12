#include "pantalla_juego.h"

PantallaJuego::PantallaJuego(SDL2pp::Renderer& renderizador)
    : Pantalla(renderizador),
      farmhouse(renderizador, "client/Assets/Farm/Environment/Tilesets_Farmhouse.png"),
      furniture(renderizador, "client/Assets/Farm/Environment/Tilesets_Furniture.png"),
      farmer(renderizador, "client/Assets/Characters/StardewValley/StardewValley_Character_Farmer Base.png"),
      townInteriors(renderizador, "client/Assets/Market/World/StradewValley/Tilesets_Town_Interiors.png"),
      textura_pico(renderizador, "client/Assets/Misc/pickaxe.png"),
      textura_espada(renderizador, "client/Assets/Misc/sword.png"),
      textura_pala(renderizador, "client/Assets/Misc/shovel.png"),
      textura_misc(renderizador, "client/Assets/Misc/town.png") {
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

void PantallaJuego::actualizar_inventario(const InventarioDTO& inventario) { 
    inventario_local = inventario;
}

void PantallaJuego::seleccionar_slot(int slot){
    if (slot >= 0 && slot < 9) { 
        slot_seleccionado = slot;
    }
}

void PantallaJuego::dibujar_pared() {
    for (int y = 0; y < 128; y += 32) {
        for (int x = 0; x < 800; x += 32) {
            renderizador.Copy(townInteriors, SDL2pp::Rect(64, 1280, 32, 32), SDL2pp::Rect(x, y, 32, 32));
        }
    }
}

void PantallaJuego::dibujar_piso() {
    for (int y = 128; y < 480; y += 32) {
        for (int x = 0; x < 800; x += 32) {
            renderizador.Copy(townInteriors, SDL2pp::Rect(0, 1584, 32, 32), SDL2pp::Rect(x, y, 32, 32));
        }
    }
}

void PantallaJuego::dibujar_jugadores() {
    for (const JugadorDTO& jugador : jugadores) {
        dibujar_jugador(jugador);
    }
}

void PantallaJuego::dibujar_jugador(const JugadorDTO& jugador) {
    int x = static_cast<int>(jugador.x);
    int y = static_cast<int>(jugador.y);
    renderizador.Copy(farmer, SDL2pp::Rect(0, 0, 16, 32), SDL2pp::Rect(x, y, 32, 64));
    if (jugador.id == id_jugador_local && static_cast<std::size_t>(slot_seleccionado) < inventario_local.casilleros.size()) {
        const CasilleroDTO& casillero = inventario_local.casilleros[slot_seleccionado];
        if (!casillero.esta_vacio) {
            SDL2pp::Rect destino_herramienta(x + 22, y + 26, 20, 20);
            dibujar_objeto(casillero.objeto, destino_herramienta);
        }
    }
}

void PantallaJuego::dibujar_inventario() {
    int cantidad_slots = 9;
    int tamanio_slot = 48;
    int separacion = 4;

    int ancho_barra = cantidad_slots * tamanio_slot + (cantidad_slots - 1) * separacion;
    int inicio_x = (800 - ancho_barra) / 2;
    int inicio_y = 410;

    int margen = 8;
    SDL2pp::Rect fondo(inicio_x - margen, inicio_y - margen, ancho_barra + margen * 2, tamanio_slot + margen * 2);
    renderizador.SetDrawColor(105, 65, 35, 255);
    renderizador.FillRect(fondo);

    renderizador.SetDrawColor(225, 185, 125, 255);
    renderizador.DrawRect(fondo);
    
    for (int i = 0; i < cantidad_slots; i++) {
        int x = inicio_x + i * (tamanio_slot + separacion);
        SDL2pp::Rect slot(x, inicio_y, tamanio_slot, tamanio_slot);
        renderizador.SetDrawColor(205, 157, 100, 255);
        renderizador.FillRect(slot);

        renderizador.SetDrawColor(105, 65, 35, 255);
        renderizador.DrawRect(slot);

        if(i == slot_seleccionado) {
            renderizador.SetDrawColor(255, 220, 0, 255);
            renderizador.DrawRect(slot);
        }

        if (static_cast<std::size_t>(i) < inventario_local.casilleros.size()) {
            const CasilleroDTO& casillero = inventario_local.casilleros[i];
            if (!casillero.esta_vacio) {
                SDL2pp::Rect destino(x + 8, inicio_y + 8, 32, 32);
                dibujar_objeto(casillero.objeto, destino);
            }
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
                
        default:
            break;
    }
}

void PantallaJuego::dibujar() {
    dibujar_pared();
    dibujar_piso();
    dibujar_jugadores();
    dibujar_inventario();
}
