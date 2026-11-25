#include "cama.h"

#include "server/juego_modelo/jugador.h"

Cama::Cama(uint32_t id, const Hitbox& hitbox, const std::string& duenio, const Posicion& punto_aparicion):
    Interactuable(id, TipoInteractuable::CAMA, TipoObjeto::CAMA, true, hitbox), duenio(duenio), punto_aparicion(punto_aparicion){}



void Cama::interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (jugador.get_nombre() != duenio) {
        resultado.a_jugador(jugador.get_id(),MensajeChat{TipoChat::ERROR, "ERROR", "Esta cama pertenece a " + duenio + "."});
        return;
    }
    resultado.a_jugador(jugador.get_id(), OfrecerDormirMensaje{});
}

bool Cama::obtener_punto_aparicion_de(const std::string& nombre_duenio, Posicion& aparicion) const {
    if (duenio != nombre_duenio) {
        return false;
    }
    aparicion = punto_aparicion;
    return true;
}

DataCama Cama::obtener_data() const {
    const Posicion pos = hitbox.get_posicion();
    return DataCama{duenio, pos.get_x(), pos.get_y(), hitbox.get_ancho(), hitbox.get_alto(), punto_aparicion.get_x(), punto_aparicion.get_y()};
}