#ifndef GAME_LOOP_H
#define GAME_LOOP_H

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>

#include "common/common_thread.h"
#include "server/juego_modelo/configuracion_juego.h"
#include "server/juego_modelo/juego.h"
#include "server/lobby/sala.h"

class GameLoop: public Thread {
private:
    // corre una partida a tiempo cte
    using RelojSistema = std::chrono::steady_clock;
    using Duracion = RelojSistema::duration;

    Sala& sala;
    Juego juego;
    std::uint64_t proxima_iteracion;

    void run() override;
    void bucle();
    void tick(std::uint64_t iteracion);
    void procesar_comandos();
    void avanzar_juego(std::uint64_t iteracion);

    void publicar_snapshot();

    void despachar(const ResultadoAccionCliente& resultado);

    // Interesa cuando: mapa e inventario iniciales, inventario después de comprar o vender,
    // respuesta a /comprar, chat privado @usuario, un regalo que se recibe
    void enviar(const AJugador& destino, const MensajeServidor& mensaje);

    // Interesa cuando: chat publico, “se paso al día siguiente”, cambio de hora, un jugador se
    // conecto o se fue,
    //  se completó un set del centro comunitario
    void enviar(const ATodos& destino, const MensajeServidor& mensaje);

    // Solo le interesan a quienes estan en dicho mapa: un enemigo aparece o muere en la caverna,
    // se riega un cultivo en la granja, un objeto cae al suelo, una trampa se activa
    void enviar(const AMapa& destino, const MensajeServidor& mensaje);

public:
    GameLoop(Sala& sala, const GestorMapas& gestor_map, const RegistroObjetos& registro_objetos,
             const ConfiguracionJuego& configuracion);
};

#endif
