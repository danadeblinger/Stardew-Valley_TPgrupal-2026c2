#ifndef MONITOR_LOBBY_H
#define MONITOR_LOBBY_H

#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "common/common_constantes.h"
#include "common/common_mensajes.h"
#include "server/juego_modelo/catalogo_mundos.h"
#include "server/juego_modelo/utiles/RNG.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"
#include "server/partida/partida.h"
#include "server/persistencia/gestor_persistencia.h"

#include "cola_actualizacion.h"
#include "resultado_union.h"


class MonitorLobby {
private:
    mutable std::mutex mtx;
    const CatalogoMundos& catalogo_mundos;
    const RegistroObjetos& registro_objetos;
    const ConfiguracionJuego& configuracion;
    GestorPersistencia persistencia;
    std::map<std::uint32_t, Partida> partidas;  // Cada partida tiene un id correspondiente

    std::unordered_map<std::uint32_t, std::uint32_t> partida_a_codigo;
    std::unordered_map<std::uint32_t, std::uint32_t> codigo_a_partida;
    RNG rng;

    std::optional<ResultadoUnion> unir_a(Sala& sala, const std::string& nombre_personaje,
                                         EstiloPelo estilo_pelo, const ColaActualizacionPtr& cola,
                                         const ColorRopa& ropa = ColorRopa{});

    // Pide ids hasta encontrar uno que no este en memoria ni en disco
    uint32_t reservar_id_partida();
    void limpiar_partidas_vacias();

public:
    explicit MonitorLobby(const CatalogoMundos& catalogo_mundos,
                          const RegistroObjetos& registro_objetos,
                          const ConfiguracionJuego& configuracion);
    MonitorLobby(const MonitorLobby&) = delete;
    MonitorLobby& operator=(const MonitorLobby&) = delete;

    // asi se frenan todos los game loops
    ~MonitorLobby();

    // crea la partida, arranca su game loop y agrega al creador
    std::optional<ResultadoUnion> crear_partida(const std::string& nombre,
                                                const std::string& nombre_personaje,
                                                EstiloPelo estilo_pelo, std::uint8_t max_jugadores,
                                                const std::string& nombre_mundo,
                                                const ColaActualizacionPtr& cola,
                                                const ColorRopa& ropa = ColorRopa{});

    std::optional<ResultadoUnion> unirse(uint32_t id_partida, const std::string& nombre_personaje,
                                         EstiloPelo estilo_pelo, const ColaActualizacionPtr& cola,
                                         const ColorRopa& ropa = ColorRopa{});

    std::optional<ResultadoUnion> unirse_por_codigo(uint32_t codigo,
                                                    const std::string& nombre_personaje,
                                                    EstiloPelo estilo_pelo,
                                                    const ColaActualizacionPtr& cola,
                                                    const ColorRopa& ropa = ColorRopa{});

    std::vector<InfoPartida> listar(const std::string& nombre_personaje) const;

    // Mundos entre los que se puede elegir al crear una partida, ordenados alfabeticamente
    std::vector<std::string> listar_mundos() const;

    std::optional<ResultadoUnion> retomar_partida(uint32_t id_partida,
                                                  const std::string& nombre_personaje,
                                                  const ColaActualizacionPtr& cola);
    std::optional<uint32_t> obtener_codigo(uint32_t id_partida);
};

#endif
