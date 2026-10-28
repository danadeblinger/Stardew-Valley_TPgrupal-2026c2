// sala.h
#ifndef SALA_H
#define SALA_H

#include <cstdint>
#include <mutex>
#include <optional>
#include <string>

#include "accion_de_jugador.h"
#include "common/common_mensajes.h"
#include "common/common_queue.h"

class Sala {
private:
    const std::string nombre;
    const std::uint8_t max_jugadores;
    mutable std::mutex mtx;
    std::uint8_t jugadores_actuales;
    std::uint32_t proximo_id;
    Queue<AccionDeJugador> cola_acciones;

public:
    Sala(const std::string& nombre, std::uint8_t max_jugadores);
    std::optional<std::uint32_t> agregar_jugador();
    void quitar_jugador();
    void encolar_accion(const AccionDeJugador& accion);
    InfoPartida obtener_info() const;
};

#endif
