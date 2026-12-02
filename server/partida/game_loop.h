#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>

#include "common/common_thread.h"
#include "server/juego_modelo/juego.h"
#include "server/juego_modelo/utiles/configuracion_juego.h"
#include "server/lobby/sala.h"
#include "server/persistencia/gestor_persistencia.h"

class GameLoop: public Thread {
private:
    // steady_clock es un reloj que avanza constantemente
    using RelojSistema = std::chrono::steady_clock;
    using Duracion = RelojSistema::duration;

    Sala& sala;
    Juego juego;
    const GestorPersistencia& persistencia;
    std::uint64_t proxima_iteracion;

    void run() override;
    void bucle();
    void tick(std::uint64_t iteracion);
    void procesar_comandos();
    void avanzar_juego(std::uint64_t iteracion);

    void publicar_snapshot();

    void despachar(const ResultadoAccionCliente& resultado);

    void enviar(const AJugador& destino, const MensajeServidor& mensaje);

    void enviar(const ATodos& destino, const MensajeServidor& mensaje);

    void enviar(const AMapa& destino, const MensajeServidor& mensaje);

public:
    GameLoop(Sala& sala, const GestorMapas& gestor_map, const RegistroObjetos& registro_objetos,
             const ConfiguracionJuego& configuracion, std::optional<DataPartida> datos_partida,
             const GestorPersistencia& persistencia);
};

#endif
