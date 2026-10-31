#include "comandos_juego.h"

#include "server/juego_modelo/juego.h"

ComandoCrearJugador::ComandoCrearJugador(std::uint32_t id_jugador): id_jugador(id_jugador) {}

ResultadoComando ComandoCrearJugador::ejecutar(Juego& juego) {
    return juego.crear_jugador(id_jugador);
}

ComandoRemoverJugador::ComandoRemoverJugador(std::uint32_t id_jugador): id_jugador(id_jugador) {}

ResultadoComando ComandoRemoverJugador::ejecutar(Juego& juego) {
    juego.remover_jugador(id_jugador);
    return {};
}

ComandoIniciarMovimiento::ComandoIniciarMovimiento(std::uint32_t id_jugador, Direccion direccion):
        id_jugador(id_jugador), direccion(direccion) {}

ResultadoComando ComandoIniciarMovimiento::ejecutar(Juego& juego) {
    juego.iniciar_movimiento_jugador(id_jugador, direccion);
    return {};
}

ComandoDetenerMovimiento::ComandoDetenerMovimiento(std::uint32_t id_jugador):
    id_jugador(id_jugador) {}

ResultadoComando ComandoDetenerMovimiento::ejecutar(Juego& juego) {
    juego.detener_movimiento_jugador(id_jugador);
    return {};
}
