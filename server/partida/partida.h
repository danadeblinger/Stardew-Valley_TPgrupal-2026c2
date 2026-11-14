#ifndef PARTIDA_H
#define PARTIDA_H

#include <cstdint>
#include <string>

#include "common/common_mensajes.h"
#include "game_loop.h"
#include "server/juego_modelo/configuracion_juego.h"
#include "server/lobby/sala.h"

class Partida {
private:
    Sala sala;
    GameLoop game_loop;

public:
    Partida(const std::string& nombre, std::uint8_t max_jugadores,
        const GestorMapas& gestor,
        const RegistroObjetos& registro_objetos,
        const ConfiguracionJuego& configuracion);
    
        Partida(const Partida&) = delete;
    Partida& operator=(const Partida&) = delete;

    Sala& obtener_sala();
    InfoPartida obtener_info() const;

    // arranca el game loop
    void iniciar();
    void detener();
};

#endif
