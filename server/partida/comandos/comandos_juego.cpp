#include "comandos_juego.h"

#include "common/common_constantes.h"
#include "common/posicion.h"
#include "server/juego_modelo/juego.h"

ComandoCrearJugador::ComandoCrearJugador(
    std::uint32_t id_jugador): id_jugador(id_jugador) {}

void ComandoCrearJugador::ejecutar(Juego& juego) {
    juego.crear_jugador(id_jugador, 
    Posicion(POSICION_INICIAL_X, POSICION_INICIAL_Y));
}

ComandoRemoverJugador::ComandoRemoverJugador(std::uint32_t id_jugador): id_jugador(id_jugador) {}

void ComandoRemoverJugador::ejecutar(Juego& juego) { 
    juego.remover_jugador(id_jugador); 
}

ComandoIniciarMovimiento::ComandoIniciarMovimiento(std::uint32_t id_jugador, Direccion direccion):
        id_jugador(id_jugador), direccion(direccion) {}

void ComandoIniciarMovimiento::ejecutar(Juego& juego) {
    juego.iniciar_movimiento_jugador(id_jugador, direccion);
}

ComandoDetenerMovimiento::ComandoDetenerMovimiento(std::uint32_t id_jugador):
    id_jugador(id_jugador) {}

void ComandoDetenerMovimiento::ejecutar(Juego& juego) {
    juego.detener_movimiento_jugador(id_jugador);
}
