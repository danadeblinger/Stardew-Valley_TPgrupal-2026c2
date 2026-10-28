#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include <unordered_map>

#include "../mapas/mapa.h"
#include "common/common_dtos.h"

#include "jugador.h"

class Juego {
private:
    Mapa mapa;
    std::unordered_map<uint32_t, Jugador> jugadores;

    bool colisiona_con_otra_entidad(uint32_t id_jugador, const Hitbox& hitbox_futura) const;

public:
    explicit Juego(const std::string& ruta_archivo_mapa);

    void crear_jugador(uint32_t id_jugador, const Posicion& posicion_inicial);
    void remover_jugador(uint32_t id_jugador);

    void iniciar_movimiento_jugador(uint32_t id_jugador, Direccion direccion);
    void detener_movimiento_jugador(uint32_t id_jugador);

    JuegoSnapshot get_snapshot() const;
    void actualizar(float delta_time);
};

#endif
