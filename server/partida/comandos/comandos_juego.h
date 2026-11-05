#ifndef COMANDOS_JUEGO_H
#define COMANDOS_JUEGO_H

#include <cstdint>
#include <string>

#include "comando.h"
#include "common/common_comandos.h"

// comandos que los hilos de la red le dejan al game loop
// ver si no hacer un archivo para cada clase

class ComandoCrearJugador: public Comando {
private:
    const std::uint32_t id_jugador;
    const std::string nombre_personaje;

public:
    ComandoCrearJugador(std::uint32_t id_jugador, const std::string& nombre_personaje);
    ResultadoMensajeCliente ejecutar(Juego& juego) override;
};

class ComandoRemoverJugador: public Comando {
private:
    const std::uint32_t id_jugador;

public:
    explicit ComandoRemoverJugador(std::uint32_t id_jugador);
    ResultadoMensajeCliente ejecutar(Juego& juego) override;
};


class ComandoIniciarMovimiento: public Comando {
private:
    const std::uint32_t id_jugador;
    const Direccion direccion;

public:
    ComandoIniciarMovimiento(std::uint32_t id_jugador, Direccion direccion);
    ResultadoMensajeCliente ejecutar(Juego& juego) override;
};


class ComandoDetenerMovimiento: public Comando {
private:
    const std::uint32_t id_jugador;

public:
    explicit ComandoDetenerMovimiento(std::uint32_t id_jugador);
    ResultadoMensajeCliente ejecutar(Juego& juego) override;
};

class ComandoChatPublico: public Comando {
private:
    const std::uint32_t id_jugador;
    const std::string texto;

public:
    ComandoChatPublico(std::uint32_t id_jugador, const std::string& texto);
    ResultadoMensajeCliente ejecutar(Juego& juego) override;
};

class ComandoChatPrivado: public Comando {
private:
    const std::uint32_t id_jugador;
    const std::string destinatario;
    const std::string texto;

public:
    ComandoChatPrivado(std::uint32_t id_jugador, const std::string& destinatario,const std::string& texto);
    ResultadoMensajeCliente ejecutar(Juego& juego) override;
};

class ComandoOfrecerRegalo: public Comando {
private:
    const std::uint32_t id_jugador;
    const std::uint32_t id_destinatario;
    const std::uint8_t casillero;
    const uint8_t cantidad;

public:
    ComandoOfrecerRegalo(std::uint32_t id_jugador, std::uint32_t id_destinatario,
                         std::uint8_t casillero, uint8_t cantidad);
    ResultadoMensajeCliente ejecutar(Juego& juego) override;
};


class ComandoResponderRegalo: public Comando {
private:
    const std::uint32_t id_jugador;
    const std::uint32_t id_emisor_del_regalo;
    const bool aceptar;

public:
    ComandoResponderRegalo(std::uint32_t id_jugador, std::uint32_t id_emisor, bool aceptar);
    ResultadoMensajeCliente ejecutar(Juego& juego) override;
};
#endif
