#include "colisiones_mapa.h"

#include "common/common_constantes.h"

ColisionesMapa::ColisionesMapa(const Mapa& mapa, const ObjetosMundo& objetos,
                               const GestorDecoraciones& decoraciones,
                               const GestorItemsSuelo& items_suelo,
                               const GestorCombate& combate):
        mapa(mapa),
        objetos(objetos),
        decoraciones(decoraciones),
        items_suelo(items_suelo),
        combate(combate) {}

bool ColisionesMapa::esta_libre_de_obstaculos(const Hitbox& hitbox,
                                              uint32_t id_objeto) const {
    return mapa.puede_ocupar(hitbox) && !objetos.bloquea_en(hitbox, id_objeto) &&
           !decoraciones.bloquea_en(hitbox);
}

bool ColisionesMapa::colisiona_con_jugadores(
        const Hitbox& hitbox, const Jugador* j,
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    const std::string& nombre_mapa = mapa.get_nombre();
    for (const auto& [id, jugador]: jugadores) {
        if (&jugador == j || jugador.get_mapa() != nombre_mapa) {
            continue;
        }
        if (j != nullptr && j->get_hitbox().colisiona_con(jugador.get_hitbox())) {
            continue;
        }
        if (hitbox.colisiona_con(jugador.get_hitbox())) {
            return true;
        }
    }
    return false;
}

bool ColisionesMapa::jugador_puede_ocupar(
        const Hitbox& hitbox, const Jugador& jugador,
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return esta_libre_de_obstaculos(hitbox) &&
           !combate.colisiona_con_enemigos(hitbox, nullptr) &&
           !colisiona_con_jugadores(hitbox, &jugador, jugadores);
}

bool ColisionesMapa::enemigo_puede_ocupar(
        const Hitbox& hitbox, const Enemigo& enemigo,
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return esta_libre_de_obstaculos(hitbox) &&
           !combate.colisiona_con_enemigos(hitbox, &enemigo) &&
           !colisiona_con_jugadores(hitbox, nullptr, jugadores);
}

bool ColisionesMapa::animal_puede_ocupar(
        const Hitbox& hitbox, uint32_t id_animal,
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return esta_libre_de_obstaculos(hitbox, id_animal) &&
           !colisiona_con_jugadores(hitbox, nullptr, jugadores);
}

bool ColisionesMapa::hay_objetos_en(const Hitbox& zona) const {
    return objetos.hay_en_zona(zona) || items_suelo.hay_en_zona(zona) ||
           decoraciones.hay_en_zona(zona);
}

bool ColisionesMapa::hay_jugadores_en(
        const Hitbox& zona, const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return colisiona_con_jugadores(zona, nullptr, jugadores);
}

Posicion ColisionesMapa::punto_aparicion_cama(const Hitbox& zona_cama) const {
    const Posicion pos = zona_cama.get_posicion();
    const float ancho = zona_cama.get_ancho();
    const float alto = zona_cama.get_alto();

    const Posicion candidatas[] = {
            Posicion(pos.get_x() - ANCHO_HITBOX_JUGADOR - 10,
                     pos.get_y() + alto - ALTO_HITBOX_JUGADOR),
            Posicion(pos.get_x() + ancho + 10, pos.get_y() + alto - ALTO_HITBOX_JUGADOR),
            Posicion(pos.get_x(), pos.get_y() + alto + 10),
            Posicion(pos.get_x(), pos.get_y() - ALTO_HITBOX_JUGADOR - 10)};

    for (const Posicion& candidata: candidatas) {
        const Hitbox hitbox_jugador(candidata, ANCHO_HITBOX_JUGADOR, ALTO_HITBOX_JUGADOR);
        if (esta_libre_de_obstaculos(hitbox_jugador)) {
            return candidata;
        }
    }
    return mapa.get_aparicion(0);
}

bool ColisionesMapa::es_zona_reservada_cama(const Hitbox& zona) const {
    for (const SpawnCama& spawn: mapa.get_spawns_camas()) {
        if (spawn.zona.colisiona_con(zona)) {
            return true;
        }
        const Posicion despertar = punto_aparicion_cama(spawn.zona);
        const Hitbox zona_despertar(despertar, ANCHO_HITBOX_JUGADOR, ALTO_HITBOX_JUGADOR);
        if (zona_despertar.colisiona_con(zona)) {
            return true;
        }
    }
    return false;
}
