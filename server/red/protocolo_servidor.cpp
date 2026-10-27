#include "protocolo_servidor.h"

#include <stdexcept>
#include <utility>

#include "common/common_constantes.h"

ProtocoloServidor::ProtocoloServidor(Socket&& socket): Protocolo(std::move(socket)) {}

PedidoLobby ProtocoloServidor::recibir_pedido_crear() {
    PedidoLobby pedido;
    pedido.tipo = TipoPedidoLobby::CREAR;
    pedido.nombre_partida = recibir_string();
    pedido.max_jugadores = recibir_uint8();
    return pedido;
}

PedidoLobby ProtocoloServidor::recibir_pedido_unirse() {
    PedidoLobby pedido;
    pedido.tipo = TipoPedidoLobby::UNIRSE;
    pedido.nombre_partida = recibir_string();
    return pedido;
}

std::optional<PedidoLobby> ProtocoloServidor::recibir_pedido_lobby() {
    const std::optional<std::uint8_t> opcode = intentar_recibir_uint8();
    if (!opcode) {
        return std::nullopt;
    }
    switch (*opcode) {
        case static_cast<std::uint8_t>(TipoPedidoLobby::CREAR):
            return recibir_pedido_crear();
        case static_cast<std::uint8_t>(TipoPedidoLobby::UNIRSE):
            return recibir_pedido_unirse();
        case static_cast<std::uint8_t>(TipoPedidoLobby::LISTAR): {
            PedidoLobby pedido;
            pedido.tipo = TipoPedidoLobby::LISTAR;
            return pedido;
        }
        default:
            throw std::invalid_argument("Pedido de lobby desconocido recibido del cliente");
    }
}

void ProtocoloServidor::enviar_partidas(const std::vector<InfoPartida>& partidas) {
    enviar_uint16(static_cast<std::uint16_t>(partidas.size()));
    for (const InfoPartida& partida: partidas) {
        enviar_string(partida.nombre);
        enviar_uint8(partida.jugadores_actuales);
        enviar_uint8(partida.max_jugadores);
    }
}

void ProtocoloServidor::enviar_respuesta_lobby(const RespuestaLobby& respuesta) {
    enviar_uint8(static_cast<std::uint8_t>(respuesta.tipo));
    enviar_uint8(respuesta.exito ? RESPUESTA_EXITO : RESPUESTA_ERROR);
    switch (respuesta.tipo) {
        case TipoPedidoLobby::CREAR:
        case TipoPedidoLobby::UNIRSE:
            if (respuesta.exito) {
                enviar_uint32(respuesta.id_jugador);
            }
            break;
        case TipoPedidoLobby::LISTAR:
            enviar_partidas(respuesta.partidas);
            break;
        default:
            throw std::invalid_argument("Tipo de respuesta de lobby desconocido");
    }
}

TipoComando ProtocoloServidor::a_tipo_comando(std::uint8_t valor) const {
    switch (valor) {
        case COMENZAR_MOVIMIENTO:
        case DETENER_MOVIMIENTO:
            return static_cast<TipoComando>(valor);
        default:
            throw std::invalid_argument("Comando desconocido recibido del cliente");
    }
}

Direccion ProtocoloServidor::a_direccion(std::uint8_t valor) const {
    switch (valor) {
        case ARRIBA:
        case ABAJO:
        case IZQUIERDA:
        case DERECHA:
            return static_cast<Direccion>(valor);
        default:
            throw std::invalid_argument("Direccion desconocida recibida del cliente");
    }
}

std::optional<Accion> ProtocoloServidor::recibir_accion() {
    const std::optional<std::uint8_t> tipo = intentar_recibir_uint8();
    if (!tipo) {
        return std::nullopt;
    }
    Accion accion;
    accion.tipo = a_tipo_comando(*tipo);
    accion.direccion = a_direccion(recibir_uint8());
    return accion;
}
