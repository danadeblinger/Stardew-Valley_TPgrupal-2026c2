#include "monitor_lobby.h"


MonitorLobby::MonitorLobby(const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos,
                           const ConfiguracionJuego& configuracion):
        gestor_mapas(gestor_mapas),
        registro_objetos(registro_objetos),
        configuracion(configuracion) {}

MonitorLobby::~MonitorLobby() {
    for (auto& entrada: partidas) {
        entrada.second.detener();
    }
}

std::optional<ResultadoUnion> MonitorLobby::unir_a(Sala& sala, const std::string& nombre_personaje,
                                                   const ColaActualizacionPtr& cola) {
    const std::optional<std::uint32_t> id = sala.agregar_jugador(nombre_personaje, cola);
    if (!id) {
        return std::nullopt;
    }
    return ResultadoUnion{sala, *id};
}

// modularizar
std::optional<ResultadoUnion> MonitorLobby::crear_partida(const std::string& nombre,
                                                          const std::string& nombre_personaje,
                                                          std::uint8_t max_jugadores,
                                                          const ColaActualizacionPtr& cola) {

    if (max_jugadores == 0 || max_jugadores > configuracion.get_max_jugadores()) {
        return std::nullopt;
    }
    std::unique_lock<std::mutex> lock(mtx);
    const auto resultado = partidas.try_emplace(nombre, nombre, max_jugadores, gestor_mapas,
                                                registro_objetos, configuracion);

    if (!resultado.second) {
        return std::nullopt;
    }

    Partida& partida = resultado.first->second;
    lock.unlock();
    partida.iniciar();
    return unir_a(partida.obtener_sala(), nombre_personaje, cola);
}

std::optional<ResultadoUnion> MonitorLobby::unirse(const std::string& nombre,
                                                   const std::string& nombre_personaje,
                                                   const ColaActualizacionPtr& cola) {
    std::unique_lock<std::mutex> lock(mtx);
    const auto it = partidas.find(nombre);
    if (it == partidas.end()) {
        return std::nullopt;
    }
    Sala& sala = it->second.obtener_sala();
    lock.unlock();
    return unir_a(sala, nombre_personaje, cola);
}

std::optional<ResultadoUnion> MonitorLobby::unirse_por_codigo(uint32_t codigo, const std::string& nombre_personaje, const ColaActualizacionPtr& cola) {
    std::unique_lock<std::mutex> lock(mtx);
    const auto it = codigo_a_partida.find(codigo);
    if (it == codigo_a_partida.end()) {
        return std::nullopt;
    }
    std::string nombre_partida = it->second;
    
    lock.unlock();
    return unirse(nombre_partida, nombre_personaje, cola);
}

/* PARA TESTEAR PODER UNIRME, COMENTEN EN EL DE ARRIBA Y DESCOMENTEN ESTE
std::optional<ResultadoUnion> MonitorLobby::unirse_por_codigo(
        uint32_t codigo,
        const std::string& nombre_personaje,
        const ColaActualizacionPtr& cola) {

    std::unique_lock<std::mutex> lock(mtx);

    // Si no se tiene el codigo, unirse a la unica partida existente.
    if (codigo == 0) {

        if (partidas.size() != 1) {
            return std::nullopt;
        }

        Sala& sala = partidas.begin()->second.obtener_sala();

        lock.unlock();

        return unir_a(sala, nombre_personaje, cola);
    }

    const auto it = codigo_a_partida.find(codigo);

    if (it == codigo_a_partida.end()) {
        return std::nullopt;
    }

    const std::string nombre_partida = it->second;

    lock.unlock();

    return unirse(nombre_partida, nombre_personaje, cola);
}
*/

std::vector<InfoPartida> MonitorLobby::listar() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<InfoPartida> lista;
    lista.reserve(partidas.size());
    for (const auto& entrada: partidas) {
        lista.push_back(entrada.second.obtener_info());
    }
    return lista;
}

std::optional<uint32_t> MonitorLobby::obtener_codigo(const std::string& nombre_partida){
    std::unique_lock <std::mutex> lock(mtx);

    if( partidas.find(nombre_partida) == partidas.end()){
        return std::nullopt;
    }

    const auto it = partida_a_codigo.find(nombre_partida);
    if (it != partida_a_codigo.end()){
        return it->second;
    }
    const ConfigCodigos& codigos = configuracion.get_codigos_info();
    uint32_t codigo = static_cast<uint32_t>(rng.obtener_entre(codigos.codigo_min, codigos.codigo_max));

    //Buscamos hasta encontrar uno diferente
    while (codigo_a_partida.find(codigo) != codigo_a_partida.end()) {
        codigo = static_cast<uint32_t>(rng.obtener_entre(codigos.codigo_min, codigos.codigo_max));
    }

    partida_a_codigo.emplace(nombre_partida, codigo);
    codigo_a_partida.emplace(codigo, nombre_partida);
    lock.unlock();
    return codigo;
}


