#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include <unordered_map>

#include "common/common_dtos.h"

#include "jugador.h"
#include "mapa.h"

class Juego {
private:
    Mapa mapa;
    std::unordered_map<uint32_t, Jugador> jugadores;

public:
    explicit Juego(const std::string& ruta_archivo_mapa);

    void crear_jugador(uint32_t id);
    void remover_jugador(uint32_t id);

    void iniciar_movimiento_jugador(uint32_t id, Direccion direccion);
    void detener_movimiento_jugador(uint32_t id);

    JuegoSnapshot get_snapshot() const;
    void actualizar(float delta_time);
};

#endif
