#ifndef COMMON_MENSAJES_H
#define COMMON_MENSAJES_H

#include <cstdint>
#include <string>
#include <vector>
#include <variant>
#include "common_comandos.h"
#include "common_dtos.h"
#include "common_opcodes_protocolo.h" 

struct PedidoLobby {
    OpcodeCliente tipo = OpcodeCliente::LISTAR; 
    std::string nombre_partida;
    std::uint8_t max_jugadores = 0;
};

struct InfoPartida {
    std::string nombre;
    std::uint8_t jugadores_actuales = 0;
    std::uint8_t max_jugadores = 0;
};

struct RespuestaLobby {
    OpcodeCliente tipo = OpcodeCliente::LISTAR;
    bool exito = false;
    std::uint32_t id_jugador = 0; 
    std::vector<InfoPartida> partidas;
};

struct Accion {
    TipoComando tipo = COMENZAR_MOVIMIENTO;
    Direccion direccion = Direccion::ARRIBA;
};

struct IniciarMovimientoMensaje {
    Direccion direccion = Direccion::ARRIBA;
};

struct DetenerMovimientoMensaje {
};

struct JugadorCreadoMensaje {
    std::uint32_t id_jugador = 0;
    MapaDatosDTO mapa;
    InventarioDTO inventario; //Inventario inicial
};

using MensajeServidor = std::variant<JuegoSnapshot, JugadorCreadoMensaje>;
using MensajeCliente = std::variant<PedidoLobby, IniciarMovimientoMensaje, DetenerMovimientoMensaje>;
#endif
