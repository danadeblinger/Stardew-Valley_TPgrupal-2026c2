// sala.h
#ifndef SALA_H
#define SALA_H

#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>

#include "accion_de_jugador.h"
#include "cola_actualizacion.h"
#include "common/common_dtos.h"
#include "common/common_mensajes.h"
#include "common/common_queue.h"

class Sala {
private:
    const std::string nombre;
    const std::uint8_t max_jugadores;
    mutable std::mutex mtx;
    std::uint32_t proximo_id;
    std::map<std::uint32_t, ColaActualizacionPtr> colas_jugadores;
    Queue<AccionDeJugador> cola_acciones;

public:
    Sala(const std::string& nombre, std::uint8_t max_jugadores);

    std::optional<std::uint32_t> agregar_jugador(const ColaActualizacionPtr& cola);
    void quitar_jugador(std::uint32_t id);
    void encolar_accion(const AccionDeJugador& accion);
    std::optional<AccionDeJugador> sacar_accion();

    // (para que use el game loop para mandar el estado a todos los jugadores)
    void publicar_snapshot(const JuegoSnapshot& snapshot);

    InfoPartida obtener_info() const;
};


#endif
