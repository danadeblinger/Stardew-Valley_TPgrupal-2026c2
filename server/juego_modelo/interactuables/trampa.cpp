#include "trampa.h"

Trampa::Trampa(const ConfigTrampa& config):
        danio(config.danio),
        segundos_inactiva(config.segundos_inactiva),
        segundos_activa(config.segundos_activa),
        temporizador(0.0f),
        activa(false) {}

bool Trampa::actualizar(float delta_time) {
    temporizador += delta_time;
    const float duracion = activa ? segundos_activa : segundos_inactiva;
    if (temporizador < duracion) {
        return false;
    }
    temporizador -= duracion;
    activa = !activa;
    golpeados.clear();
    return true;
}

EstadoObjeto Trampa::get_estado() const {
    return activa ? EstadoObjeto::ETAPA_1 : EstadoObjeto::ETAPA_0;
}

uint16_t Trampa::danio_actual() const {
    return static_cast<uint16_t>(activa ? danio : 0);
}

bool Trampa::registrar_golpe(uint32_t id_jugador) {
    return golpeados.insert(id_jugador).second;
}