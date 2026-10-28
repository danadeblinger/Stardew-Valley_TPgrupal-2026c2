#ifndef COMMON_MENSAJES_H
#define COMMON_MENSAJES_H

#include <cstdint>
#include <string>
#include <vector>

#include "common_comandos.h"

enum class TipoPedidoLobby : std::uint8_t { CREAR = 0x01, UNIRSE = 0x02, LISTAR = 0x03 };

enum class TipoMensajeServidor : std::uint8_t { SNAPSHOT = 0x10 };

struct PedidoLobby {
    TipoPedidoLobby tipo = TipoPedidoLobby::LISTAR;
    std::string nombre_partida;
    std::uint8_t max_jugadores = 0;
};

struct InfoPartida {
    std::string nombre;
    std::uint8_t jugadores_actuales = 0;
    std::uint8_t max_jugadores = 0;
};

struct RespuestaLobby {
    TipoPedidoLobby tipo = TipoPedidoLobby::LISTAR;
    bool exito = false;
    std::uint32_t id_jugador = 0; 
    std::vector<InfoPartida> partidas;
};

struct Accion {
    TipoComando tipo = COMENZAR_MOVIMIENTO;
    Direccion direccion = ARRIBA;
};

#endif
