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
#include "server/partida/comandos/comando.h"

class Sala {
private:
    const std::string nombre;
    const std::uint8_t max_jugadores;
    mutable std::mutex mtx;
    std::uint32_t proximo_id;
    std::map<std::uint32_t, ColaActualizacionPtr> colas_jugadores;
    Queue<ComandoPtr> cola_comandos;

    ComandoPtr crear_comando(const AccionDeJugador& accion) const;

public:
    Sala(const std::string& nombre, std::uint8_t max_jugadores);

    std::optional<std::uint32_t> agregar_jugador(const ColaActualizacionPtr& cola);
    
    void quitar_jugador(std::uint32_t id);
    
    void encolar_accion(const AccionDeJugador& accion);

    std::optional<ComandoPtr> sacar_comando();

    // false si la cola del jugador estaba llena y no se pudo entregar
    bool publicar_inventario(std::uint32_t id, const InventarioDTO& inventario);

    void publicar_snapshot(const JuegoSnapshot& snapshot);

    void cerrar();

    InfoPartida obtener_info() const;
};


#endif
