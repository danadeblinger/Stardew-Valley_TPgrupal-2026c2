#ifndef COMMON_MENSAJES_H
#define COMMON_MENSAJES_H

#include <cstdint>
#include <string>
#include <vector>
#include <variant>
#include "common_comandos.h"
#include "common_dtos.h"
#include "common_opcodes_protocolo.h" 

// Lo que el cliente le manda al servidor

// ---- Lobby ----
struct PedidoLobby {
    OpcodeCS tipo = OpcodeCS::LISTAR;
    std::string nombre_partida;
    std::string nombre_personaje;
    std::uint8_t max_jugadores = 0;
};

// ---- Juego: lo que arma el cliente para enviar ----
struct IniciarMovimientoMensaje {
    Direccion direccion = Direccion::ARRIBA;
};

struct DetenerMovimientoMensaje {};

struct ChatPublicoMensaje {
    std::string texto;
};

struct ChatPrivadoMensaje {
    std::string destinatario;
    std::string texto;
};

using MensajeCliente = std::variant<PedidoLobby, IniciarMovimientoMensaje, DetenerMovimientoMensaje, ChatPublicoMensaje, ChatPrivadoMensaje>;

//============================================
struct Accion {
    TipoComando tipo = COMENZAR_MOVIMIENTO;
    Direccion direccion = Direccion::ARRIBA;  // movimiento
    std::string texto; // chat
    std::string destinatario; // solo chat_privado
    std::uint32_t id_objetivo = 0;  // regalos: destino al ofrecer, origen al responder
    std::uint8_t casillero = 0;// Para ofrecer_regalo
    std::uint8_t cantidad = 0; //Para ofrecer_regalo
    bool es_aceptado = false; //Para responder_regalo
};
//============================================

// Lo que el servidor le manda a los clientes

// ---- Lobby ----
struct InfoPartida {
    std::string nombre;
    std::uint8_t jugadores_actuales = 0;
    std::uint8_t max_jugadores = 0;
};

struct RespuestaLobby {
    OpcodeCS tipo = OpcodeCS::LISTAR;  // a qué pedido responde
    bool exito = false;
    std::uint32_t id_jugador = 0;
    std::vector<InfoPartida> partidas;
};

// ---- Juego ----
enum class TipoChat : std::uint8_t { PUBLICO, PRIVADO, NPC, ERROR };

struct MensajeChat {
    TipoChat tipo = TipoChat::ERROR;
    std::string emisor;
    std::string texto;
};

struct JugadorCreadoMensaje {
    std::uint32_t id_jugador = 0;
    MapaDatosDTO mapa;
    InventarioDTO inventario;  // inventario inicial
};

struct InventarioActualizadoMensaje {
    InventarioDTO inventario;
};

struct InfoJugadorMensaje {
    std::uint32_t id_jugador = 0;
    std::string nombre;
};

struct RegaloRecibidoMensaje {
    std::uint32_t id_origen = 0;
    TipoObjeto objeto = TipoObjeto::NINGUNO;
    Calidad calidad = Calidad::BASE;
    std::uint8_t cantidad = 0;
};

struct ResultadoRegaloMensaje {
    bool aceptado = false;
    std::string nombre_destinatario; // quien respondio el regalo
};

using MensajeServidor = std::variant<JuegoSnapshot, JugadorCreadoMensaje, InventarioActualizadoMensaje, MensajeChat, InfoJugadorMensaje, RegaloRecibidoMensaje, ResultadoRegaloMensaje>;

#endif