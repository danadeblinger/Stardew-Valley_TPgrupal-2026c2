#include "monitor_lobby.h"

// Sacar cuando quite el reference_wrapper en ResultadoUNion y ponga la ref &
#include <functional>  

std::optional<ResultadoUnion> MonitorLobby::unir_a(Sala& sala, const ColaActualizacionPtr& cola) {
    const std::optional<std::uint32_t> id = sala.agregar_jugador(cola);
    if (!id) {
        return std::nullopt;
    }
    return ResultadoUnion{std::ref(sala), *id}; // el std::ref sacarlo 
}

std::optional<ResultadoUnion> MonitorLobby::crear_partida(const std::string& nombre,
    std::uint8_t max_jugadores,
    const ColaActualizacionPtr& cola) {
    if (max_jugadores == 0) {
        return std::nullopt;
    }
    std::lock_guard<std::mutex> lock(mtx);
    const auto resultado = salas.try_emplace(nombre, nombre, max_jugadores);
    if (!resultado.second) {
        return std::nullopt;
    }
    return unir_a(resultado.first->second, cola);
}

std::optional<ResultadoUnion> MonitorLobby::unirse(const std::string& nombre,
    const ColaActualizacionPtr& cola) {
    std::lock_guard<std::mutex> lock(mtx);
    const auto it = salas.find(nombre);
    if (it == salas.end()) {
        return std::nullopt;
    }
    return unir_a(it->second, cola);
}

std::vector<InfoPartida> MonitorLobby::listar() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<InfoPartida> lista;
    lista.reserve(salas.size());
    for (const auto& entrada: salas) {
        lista.push_back(entrada.second.obtener_info());
    }
    return lista;
}
