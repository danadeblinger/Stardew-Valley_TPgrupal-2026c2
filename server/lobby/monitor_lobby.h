#ifndef MONITOR_LOBBY_H
#define MONITOR_LOBBY_H

#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include "common/common_mensajes.h"
#include "server/juego_modelo/configuracion_juego.h"
#include "server/partida/partida.h"

#include "cola_actualizacion.h"
#include "resultado_union.h"
#include "server/juego_modelo/RNG.h"
#include "server/persistencia/gestor_persistencia.h"

class MonitorLobby {
private:
    mutable std::mutex mtx;
    const GestorMapas& gestor_mapas;
    const RegistroObjetos& registro_objetos;
    const ConfiguracionJuego& configuracion;
    GestorPersistencia persistencia;
    std::map<std::string, Partida> partidas;

    //Si pide otra vez el codigo de la partida, sera el mismo
    std::unordered_map<std::string, std::uint32_t> partida_a_codigo;
    std::unordered_map<std::uint32_t, std::string> codigo_a_partida;
    RNG rng;


    std::optional<ResultadoUnion> unir_a(Sala& sala, const std::string& nombre_personaje,
                                         const ColaActualizacionPtr& cola);

public:
    explicit MonitorLobby(const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos,
                          const ConfiguracionJuego& configuracion);
    MonitorLobby(const MonitorLobby&) = delete;
    MonitorLobby& operator=(const MonitorLobby&) = delete;

    // asi se frenan todos los game loops
    ~MonitorLobby();

    // crea la partida, arranca su game loop y agrega al creador
    std::optional<ResultadoUnion> crear_partida(const std::string& nombre,
                                                const std::string& nombre_personaje,
                                                std::uint8_t max_jugadores,
                                                const ColaActualizacionPtr& cola);

    std::optional<ResultadoUnion> unirse(const std::string& nombre,
                                         const std::string& nombre_personaje,
                                         const ColaActualizacionPtr& cola);
    
    std::optional<ResultadoUnion> unirse_por_codigo(uint32_t codigo,const std::string& nombre_personaje, const ColaActualizacionPtr& cola);

    std::vector<InfoPartida> listar(const std::string& nombre_personaje) const;

    std::optional<ResultadoUnion> retomar_partida(const std::string& nombre_partida, const std::string& nombre_personaje,const ColaActualizacionPtr& cola);
    std::optional<uint32_t> obtener_codigo(const std::string& nombre_partida);
};

#endif
