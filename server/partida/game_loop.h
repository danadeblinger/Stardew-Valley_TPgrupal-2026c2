#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>

#include "common/common_thread.h"
#include "server/juego_modelo/juego.h"
#include "server/lobby/sala.h"

class GameLoop: public Thread {
private:
    // corre una partida a tiempo cte
    using Reloj = std::chrono::steady_clock;
    using Duracion = Reloj::duration;

    Sala& sala;
    const std::string ruta_mapa;
    Juego juego;
    std::uint64_t proxima_iteracion;

    void run() override;
    void bucle();
    void tick(std::uint64_t iteracion);
    void procesar_comandos();
    void avanzar_juego(std::uint64_t iteracion);
    void publicar_inventarios();

public:
    GameLoop(Sala& sala, const std::string& ruta_mapa);
};

#endif
