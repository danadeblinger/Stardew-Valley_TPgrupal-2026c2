#include "monitor_lobby.h"

// Sacar cuando quite el reference_wrapper en ResultadoUNion y ponga la ref &
#include <functional>  

MonitorLobby::MonitorLobby(const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos): gestor_mapas(gestor_mapas), registro_objetos(registro_objetos) {}

MonitorLobby::~MonitorLobby() {
    for (auto& entrada: partidas) {
        entrada.second.detener();
    }
}

std::optional<ResultadoUnion> MonitorLobby::unir_a(Sala& sala, const std::string& nombre_personaje, const ColaActualizacionPtr& cola) {
    const std::optional<std::uint32_t> id = sala.agregar_jugador(nombre_personaje, cola);
    if (!id) {
        return std::nullopt;
    }
    return ResultadoUnion{std::ref(sala), *id}; // el std::ref sacarlo 
}

// modularizar
std::optional<ResultadoUnion> MonitorLobby::crear_partida(const std::string& nombre, const std::string& nombre_personaje,
    std::uint8_t max_jugadores,
    const ColaActualizacionPtr& cola) {
    
    if (max_jugadores == 0) {
        return std::nullopt;
    }
    
    std::lock_guard<std::mutex> lock(mtx);
    const auto resultado = partidas.try_emplace(nombre, nombre, max_jugadores, gestor_mapas, registro_objetos);
    
    if (!resultado.second) {
        return std::nullopt;
    }
    
    Partida& partida = resultado.first->second;
    partida.iniciar();
    return unir_a(partida.obtener_sala(), nombre_personaje, cola);
}

std::optional<ResultadoUnion> MonitorLobby::unirse(const std::string& nombre, const std::string& nombre_personaje,
    const ColaActualizacionPtr& cola) {
    std::lock_guard<std::mutex> lock(mtx);
    const auto it = partidas.find(nombre);
    if (it == partidas.end()) {
        return std::nullopt;
    }
    return unir_a(it->second.obtener_sala(), nombre_personaje, cola );
}

std::vector<InfoPartida> MonitorLobby::listar() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<InfoPartida> lista;
    lista.reserve(partidas.size());
    for (const auto& entrada: partidas) {
        lista.push_back(entrada.second.obtener_info());
    }
    return lista;
}
