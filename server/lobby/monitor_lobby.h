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

class MonitorLobby {
private:
    mutable std::mutex mtx;
    const GestorMapas& gestor_mapas;
    const RegistroObjetos& registro_objetos;
    const ConfiguracionJuego& configuracion;
    std::map<std::string, Partida> partidas;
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

    std::vector<InfoPartida> listar() const;
};

#endif
