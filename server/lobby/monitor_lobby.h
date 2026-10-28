// monitor_lobby.h
#ifndef MONITOR_LOBBY_H
#define MONITOR_LOBBY_H

#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include "common/common_mensajes.h"
#include "resultado_union.h"
#include "sala.h"

class MonitorLobby {
private:
    mutable std::mutex mtx;
    std::map<std::string, Sala> salas;

    std::optional<ResultadoUnion> unir_a(Sala& sala);

public:
    MonitorLobby() = default;
    MonitorLobby(const MonitorLobby&) = delete;
    MonitorLobby& operator=(const MonitorLobby&) = delete;

    std::optional<ResultadoUnion> crear_partida(const std::string& nombre,
        std::uint8_t max_jugadores);

    std::optional<ResultadoUnion> unirse(const std::string& nombre);
    std::vector<InfoPartida> listar() const;
};

#endif
