#ifndef TRAMPA_H
#define TRAMPA_H

#include <cstdint>
#include <unordered_set>

#include "server/juego_modelo/configuracion_juego.h"

#include "interactuable.h"

// Se activa y desactiva por tiempo
class Trampa: public Interactuable {
private:
    const uint16_t danio;
    const float segundos_inactiva;
    const float segundos_activa;
    float temporizador;
    bool activa;
    std::unordered_set<uint32_t> golpeados;
    const Direccion orientacion;

public:
    Trampa(uint32_t id, TipoObjeto tipo, const Hitbox& hitbox, const ConfigTrampa& config, Direccion orientacion);
    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
    void actualizar(float delta_time, MundoMapa& mundo, const std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado) override;
    EstadoObjeto get_estado() const override;
    uint16_t danio_actual() const override;
    bool registrar_golpe(uint32_t id_jugador) override;
    Direccion get_orientacion() const override;
};

#endif
