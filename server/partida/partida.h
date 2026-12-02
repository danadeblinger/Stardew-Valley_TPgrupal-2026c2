#ifndef PARTIDA_H
#define PARTIDA_H

#include <cstdint>
#include <string>

#include "common/common_mensajes.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"
#include "server/lobby/sala.h"
#include "server/persistencia/gestor_persistencia.h"

#include "game_loop.h"

class Partida {
private:
    Sala sala;
    GameLoop game_loop;

public:
    Partida(std::uint32_t id, const std::string& nombre, const std::string& duenio,
            std::uint8_t max_jugadores, const GestorMapas& gestor_mapas,
            const RegistroObjetos& registro_objetos, const ConfiguracionJuego& configuracion,
            std::optional<DataPartida> data_guardada_partida,
            const GestorPersistencia& gestor_persistencia);

    Partida(const Partida&) = delete;
    Partida& operator=(const Partida&) = delete;

    Sala& obtener_sala();
    InfoPartida obtener_info() const;

    // arranca el game loop
    void iniciar();
    void detener();
};

#endif
