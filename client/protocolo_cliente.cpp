#include "protocolo_cliente.h"

#include <utility>
#include <stdexcept>
#include <cstdint>
#include <vector>

ProtocoloCliente::ProtocoloCliente(Socket&& socket)
    : Protocolo(std::move(socket)){}

void ProtocoloCliente::enviar_accion(const Accion& accion){
    enviar_uint8(accion.tipo);
    enviar_uint8(static_cast<uint8_t>(accion.direccion));
}
std::vector<InfoPartida> ProtocoloCliente::recibir_lista_partidas() {
    std::vector<InfoPartida> partidas;
    std::uint16_t cantidad = recibir_uint16();
    
    for (std::uint16_t i = 0; i < cantidad; i++) {
        InfoPartida partida;
        partida.nombre = recibir_string();
        partida.jugadores_actuales = recibir_uint8();
        partida.max_jugadores = recibir_uint8();
        partidas.push_back(partida);
    }
    return partidas;
}

std::uint32_t ProtocoloCliente::recibir_id_jugador() {
    return recibir_uint32();
}

RespuestaLobby ProtocoloCliente::recibir_respuesta_lobby() {
    RespuestaLobby respuesta;
    respuesta.tipo = static_cast<OpcodeCliente>(recibir_uint8());
    std::uint8_t resultado = recibir_uint8();

    if (resultado == RESPUESTA_EXITO) {
        respuesta.exito = true;
    } else {
        respuesta.exito = false;
    }

    switch (respuesta.tipo) {
    case OpcodeCliente::CREAR_PARTIDA:
        if (respuesta.exito) {
            respuesta.id_jugador = recibir_id_jugador();
        }
        break;

    case OpcodeCliente::UNIRSE:
        if (respuesta.exito) {
            respuesta.id_jugador = recibir_id_jugador();
        }
        break;

    case OpcodeCliente::LISTAR:
        respuesta.partidas = recibir_lista_partidas();
        break;

    default:
        throw std::runtime_error("error: opcode desconocido en la respuesta del lobby");
    }

    return respuesta;
}

void ProtocoloCliente::enviar_pedido_lobby(const PedidoLobby& pedido) {
    enviar_uint8(static_cast<std::uint8_t>(pedido.tipo));

    switch (pedido.tipo) {
    case OpcodeCliente::CREAR_PARTIDA:
        enviar_string(pedido.nombre_partida);
        enviar_uint8(pedido.max_jugadores);
        break;

    case OpcodeCliente::UNIRSE:
        enviar_string(pedido.nombre_partida);
        break;

    case OpcodeCliente::LISTAR:
        break;

    default:
        throw std::runtime_error("error: opcode desconocido en el envio al lobby");
    }
}

std::vector<JugadorDTO> ProtocoloCliente::recibir_jugadores() {
    std::vector<JugadorDTO> jugadores;
    std::uint16_t cantidad = recibir_uint16();

    for (std::uint16_t i = 0; i < cantidad; i++) {
        JugadorDTO jugador;
        jugador.id = recibir_uint32();
        jugador.x = recibir_float();
        jugador.y = recibir_float();
        jugadores.push_back(jugador);
    }

    return jugadores;
}

std::vector<EnemigoDTO> ProtocoloCliente::recibir_enemigos() {
    std::vector<EnemigoDTO> enemigos;
    std::uint16_t cantidad = recibir_uint16();

    for (std::uint16_t i = 0; i < cantidad; i++) {
        EnemigoDTO enemigo;
        enemigo.id = recibir_uint32();
        enemigo.x = recibir_float();
        enemigo.y = recibir_float();
        enemigos.push_back(enemigo);
    }

    return enemigos;
}

std::vector<ObjetoDTO> ProtocoloCliente::recibir_items() {
    std::vector<ObjetoDTO> items;
    std::uint16_t cantidad = recibir_uint16();

    for (std::uint16_t i = 0; i < cantidad; i++) {
        ObjetoDTO item;
        item.id = recibir_uint32();
        item.tipo = static_cast<TipoObjeto>(recibir_uint8());
        item.x = recibir_float();
        item.y = recibir_float();
        items.push_back(item);
    }

    return items;
}
JuegoSnapshot ProtocoloCliente::recibir_snapshot() {
    const std::uint8_t tipo = recibir_uint8();
    if (tipo != static_cast<std::uint8_t>(OpcodeServidor::SNAPSHOT)){
        throw std::runtime_error("Error en el tipo de mensaje recibido del servidor");
    }
    JuegoSnapshot snapshot;
    snapshot.jugadores = recibir_jugadores();
    snapshot.enemigos = recibir_enemigos();
    snapshot.items = recibir_items();

    return snapshot;
}
