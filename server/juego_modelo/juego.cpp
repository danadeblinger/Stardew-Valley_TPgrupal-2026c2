#include "juego.h"
#include <cmath>

Juego::Juego(const GestorMapas& gestor_mapas): gestor_mapas(gestor_mapas) {}


bool Juego::colisiona_con_otra_personaje(uint32_t id, const std::string& nombre_mapa,
                                       const Hitbox& hitbox_futura) const {
    for (const auto& [otro_id, jugador]: jugadores) {
        if (otro_id == id || jugador.get_mapa() != nombre_mapa) {
            continue;
        }
        if (hitbox_futura.colisiona_con(jugador.get_hitbox())) {
            return true;
        }
    }
    return false;
}

bool Juego::hay_jugador_cerca(const Posicion& punto) const {
    const float radio = TAMANIO_TILE;
    for (const auto& [id, jugador]: jugadores) {
        const Posicion& p = jugador.get_hitbox().get_posicion();
        if (std::hypot(p.get_x() - punto.get_x(), p.get_y() - punto.get_y()) < radio)
            return true;
    }
    return false;
}

Posicion Juego::elegir_spawn(const Mapa& mapa) const {
    for (std::size_t i = 0; i < mapa.cantidad_de_apariciones(); ++i) {
        Posicion candidata = mapa.get_aparicion(i);
        if (!hay_jugador_cerca(candidata))
            return candidata;
    }
    return mapa.get_aparicion(0);
}

ResultadoComando Juego::crear_jugador(uint32_t id_jugador) {
    const Mapa& mapa = gestor_mapas.obtener_mapa(NOMBRE_MAPA_INICIAL);

    auto insercion = jugadores.try_emplace(id_jugador, id_jugador, elegir_spawn(mapa), 70);
    Jugador& jugador = insercion.first->second;
    jugador.set_mapa(NOMBRE_MAPA_INICIAL);

    ResultadoComando resultado;
    resultado.a_jugador(id_jugador, JugadorCreadoMensaje{id_jugador, mapa.get_dto(),
                                                         jugador.get_inventario_dto()});
    return resultado;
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

std::vector<uint32_t> Juego::ids_en_mapa(const std::string& nombre_mapa) const {
    std::vector<uint32_t> ids;
    for (const auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() == nombre_mapa) {
            ids.push_back(id);
        }
    }
    return ids;
}

std::vector<uint32_t> Juego::ids_jugadores() const {
    std::vector<uint32_t> ids;
    ids.reserve(jugadores.size());
    for (const auto& [id, jugador]: jugadores) {
        ids.push_back(id);
    }
    return ids;
}

JuegoSnapshot Juego::get_snapshot() const {
    JuegoSnapshot snapshot;
    for (const auto& [id, jugador]: jugadores) {
        snapshot.jugadores.push_back(jugador.get_jugador_dto());
    }
    return snapshot;
}


ResultadoComando Juego::actualizar(float delta_time) {
    for (auto& [id, jugador]: jugadores) {
        if (!jugador.esta_moviendose()) {
            continue;
        }
        const Mapa& mapa = gestor_mapas.obtener_mapa(jugador.get_mapa());

        Posicion posicion_futura = jugador.mover(delta_time);
        Hitbox hitbox_futura = jugador.get_hitbox();
        hitbox_futura.actualizar_posicion(posicion_futura);

        if (mapa.puede_ocupar(hitbox_futura) &&
            !colisiona_con_otra_personaje(id, jugador.get_mapa(), hitbox_futura)) {
            jugador.actualizar_posicion(posicion_futura);
        }
    }

    return {}; //Por ahora el mundo no genera mensajes propios, pero queda listo para cuando los genere (cambio de día, cultivos)
}
