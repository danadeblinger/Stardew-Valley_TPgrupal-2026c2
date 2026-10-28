#include "juego.h"


Juego::Juego(const std::string& ruta_archivo_mapa): mapa(ruta_archivo_mapa) {}


bool Juego::colisiona_con_otra_entidad(uint32_t id_jugador, const Hitbox& hitbox_futura) const {
    for (const auto& [id, jugador]: jugadores) {
        if (id == id_jugador) {
            continue;
        }
        if (hitbox_futura.colisiona_con(jugador.get_hitbox())) {
            return true;
        }
    }
    return false;
}

void Juego::crear_jugador(uint32_t id_jugador, const Posicion& posicion_inicial) {
    Jugador jugador = Jugador(id_jugador, posicion_inicial, 70);
    jugadores.emplace(id_jugador, jugador);
}

void Juego::remover_jugador(uint32_t id) { jugadores.erase(id); }

void Juego::iniciar_movimiento_jugador(uint32_t id_jugador, Direccion direccion) {
    auto jugador = jugadores.find(id_jugador);

    if (jugador != jugadores.end()) {
        jugador->second.iniciar_movimiento(direccion);
    }
}

void Juego::detener_movimiento_jugador(uint32_t id) {
    auto jugador = jugadores.find(id);

    if (jugador != jugadores.end()) {
        jugador->second.detener_movimiento();
    }
}

JuegoSnapshot Juego::get_snapshot() const {
    JuegoSnapshot snapshot;
    for (const auto& [id, jugador]: jugadores) {
        snapshot.jugadores.push_back(jugador.get_jugador_dto());
    }
    return snapshot;
}

void Juego::actualizar(float delta_time) {
    for (auto& [id, jugador]: jugadores) {
        if (!jugador.esta_moviendose()) {
            continue;
        }

        Posicion posicion_futura = jugador.mover(delta_time);

        Hitbox hitbox_futura = jugador.get_hitbox();
        hitbox_futura.actualizar_posicion(posicion_futura);

        if (mapa.puede_transitar(hitbox_futura) && !mapa.hay_colision(hitbox_futura) &&
            !colisiona_con_otra_entidad(id, hitbox_futura)) {
            jugador.actualizar_posicion(posicion_futura);
        }
    }
}
