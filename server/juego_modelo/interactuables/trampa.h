#ifndef TRAMPA_H
#define TRAMPA_H

#include <cstdint>
#include <unordered_set>

#include "common/common_constantes.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"

class Trampa {
private:
    uint16_t danio;
    float segundos_inactiva;
    float segundos_activa;
    float temporizador;
    bool activa;
    std::unordered_set<uint32_t> golpeados;

public:
    explicit Trampa(const ConfigTrampa& config);

    // Devuelve true si cambió de estado (activa <-> inactiva)
    bool actualizar(float delta_time);
    EstadoObjeto get_estado() const;
    uint16_t danio_actual() const;
    bool registrar_golpe(uint32_t id_jugador);
};

#endif
