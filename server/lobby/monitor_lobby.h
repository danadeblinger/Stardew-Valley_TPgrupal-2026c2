#ifndef MONITOR_LOBBY_H
#define MONITOR_LOBBY_H

#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include "cola_actualizacion.h"
#include "common/common_mensajes.h"
#include "resultado_union.h"
#include "sala.h"

class MonitorLobby {
private:
    mutable std::mutex mtx;
    std::map<std::string, Sala> salas;
    std::optional<ResultadoUnion> unir_a(Sala& sala, const ColaActualizacionPtr& cola);

public:
    MonitorLobby() = default;
    MonitorLobby(const MonitorLobby&) = delete;
    MonitorLobby& operator=(const MonitorLobby&) = delete;

    std::optional<ResultadoUnion> crear_partida(const std::string& nombre,
        std::uint8_t max_jugadores,
        const ColaActualizacionPtr& cola);

    std::optional<ResultadoUnion> unirse(const std::string& nombre,
        const ColaActualizacionPtr& cola);

    std::vector<InfoPartida> listar() const;
};

#endif
