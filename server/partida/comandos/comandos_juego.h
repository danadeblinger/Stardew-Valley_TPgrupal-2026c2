#ifndef COMANDOS_JUEGO_H
#define COMANDOS_JUEGO_H

#include <cstdint>

#include "comando.h"
#include "common/common_comandos.h"

// comandos que los hilos de la red le dejan al game loop
// ver si no hacer un archivo para cada clase

class ComandoCrearJugador: public Comando {
private:
    const std::uint32_t id_jugador;

public:
    explicit ComandoCrearJugador(std::uint32_t id_jugador);
    ResultadoComando ejecutar(Juego& juego) override;
};


class ComandoRemoverJugador: public Comando {
private:
    const std::uint32_t id_jugador;

public:
    explicit ComandoRemoverJugador(std::uint32_t id_jugador);
    ResultadoComando ejecutar(Juego& juego) override;
};


class ComandoIniciarMovimiento: public Comando {
private:
    const std::uint32_t id_jugador;
    const Direccion direccion;

public:
    ComandoIniciarMovimiento(std::uint32_t id_jugador, Direccion direccion);
    ResultadoComando ejecutar(Juego& juego) override;
};


class ComandoDetenerMovimiento: public Comando {
private:
    const std::uint32_t id_jugador;

public:
    explicit ComandoDetenerMovimiento(std::uint32_t id_jugador);
    ResultadoComando ejecutar(Juego& juego) override;
};

#endif
