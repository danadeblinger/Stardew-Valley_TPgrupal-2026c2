#include "protocolo_servidor.h"

#include <stdexcept>
#include <utility>
#include <type_traits>
#include <variant>
#include "common/common_constantes.h"

ProtocoloServidor::ProtocoloServidor(Socket&& socket): Protocolo(std::move(socket)) {}

// ------------------------
// RECEPCIÓN DE LOBBY
// ------------------------

PedidoLobby ProtocoloServidor::recibir_pedido_crear() {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCliente::CREAR_PARTIDA;
    pedido.nombre_partida = recibir_string();
    pedido.max_jugadores = recibir_uint8();
    return pedido;
}

PedidoLobby ProtocoloServidor::recibir_pedido_unirse() {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCliente::UNIRSE;
    pedido.nombre_partida = recibir_string();
    return pedido;
}

std::optional<PedidoLobby> ProtocoloServidor::recibir_pedido() {
    const std::optional<std::uint8_t> opcode_recibido = intentar_recibir_uint8();
    if (!opcode_recibido) {
        return std::nullopt;
    }

    OpcodeCliente opcode = static_cast<OpcodeCliente>(*opcode_recibido);
    switch (opcode) {
        case OpcodeCliente::CREAR_PARTIDA:
            return recibir_pedido_crear();
        case OpcodeCliente::UNIRSE:
            return recibir_pedido_unirse();
        case OpcodeCliente::LISTAR: {
            PedidoLobby pedido;
            pedido.tipo = OpcodeCliente::LISTAR;
            return pedido;
        }
        default:
            throw std::invalid_argument("Opcode de lobby desconocido recibido del cliente");
    }
}

// --------------------------------
// RECEPCIÓN DE ACCIONES DE JUEGO 
// --------------------------------

std::optional<Accion> ProtocoloServidor::recibir_accion() {
    const std::optional<std::uint8_t> opcode_recibido = intentar_recibir_uint8();
    if (!opcode_recibido) {
        return std::nullopt;
    }

    OpcodeCliente opcode = static_cast<OpcodeCliente>(*opcode_recibido);
    Accion accion;

    switch (opcode) {
        case OpcodeCliente::INICIAR_MOVIMIENTO: {
            accion.tipo = TipoComando::COMENZAR_MOVIMIENTO;
            std::uint8_t dir = recibir_uint8();
            accion.direccion = static_cast<Direccion>(dir);
            break;
        }
        case OpcodeCliente::DETENER_MOVIMIENTO: {
            accion.tipo = TipoComando::DETENER_MOVIMIENTO;
            break;
        }
        default:
            throw std::invalid_argument("Opcode de acción de juego desconocido recibido");
    }
    return accion;
}

// -------------------------------
// ENVIO DE RESPUESTAS Y MENSAJES 
// -------------------------------

void ProtocoloServidor::enviar_respuesta_lobby(const RespuestaLobby& respuesta) {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeServidor::RESPUESTA_LOBBY));
    enviar_uint8(static_cast<std::uint8_t>(respuesta.tipo));
    enviar_uint8(respuesta.exito ? RESPUESTA_EXITO : RESPUESTA_ERROR);
    
    // Dependiendo del tipo de pedido, enviamos su payload correspondiente
    if (respuesta.tipo == OpcodeCliente::CREAR_PARTIDA || respuesta.tipo == OpcodeCliente::UNIRSE) {
        if (respuesta.exito) {
            enviar_uint32(respuesta.id_jugador);
        }
    } else if (respuesta.tipo == OpcodeCliente::LISTAR) {
        enviar_partidas(respuesta.partidas);
    }
}

void ProtocoloServidor::enviar_mensaje(const MensajeServidor& mensaje) {
    std::visit(
        [this](const auto& respuesta) {
            using T = std::decay_t<decltype(respuesta)>;
            if constexpr (std::is_same_v<T, JuegoSnapshot>) {
                this->enviar_snapshot(respuesta);
            } else if constexpr (std::is_same_v<T, JugadorCreadoMensaje>) {
                this->enviar_jugador_creado(respuesta);
            }
        },
        mensaje);
}

void ProtocoloServidor::enviar_partidas(const std::vector<InfoPartida>& partidas) {
    enviar_uint16(static_cast<std::uint16_t>(partidas.size()));
    for (const InfoPartida& partida: partidas) {
        enviar_string(partida.nombre);
        enviar_uint8(partida.jugadores_actuales);
        enviar_uint8(partida.max_jugadores);
    }
}

void ProtocoloServidor::enviar_jugadores(const std::vector<JugadorDTO>& jugadores) {
    enviar_uint16(static_cast<std::uint16_t>(jugadores.size()));
    for (const JugadorDTO& jugador: jugadores) {
        enviar_uint32(jugador.id);
        enviar_float(jugador.x);
        enviar_float(jugador.y);
        enviar_uint8(static_cast<std::uint8_t>(jugador.dir));
        enviar_bool(jugador.esta_moviendose);
    }
}

void ProtocoloServidor::enviar_snapshot(const JuegoSnapshot& snapshot) {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeServidor::SNAPSHOT));
    enviar_jugadores(snapshot.jugadores);
    //enviar_enemigos(snapshot.enemigos);
    //enviar_items(snapshot.items);
}

void ProtocoloServidor::enviar_inventario_datos(const InventarioDTO& inventario) {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeServidor::INVENTARIO_ACTUALIZACION));
    enviar_uint8(inventario.capacidad_maxima);
    enviar_uint16(static_cast<std::uint16_t>(inventario.casilleros.size()));
    for (const auto& casillero : inventario.casilleros) {
        enviar_uint8(static_cast<std::uint8_t>(casillero.objeto));
        enviar_uint8(static_cast<std::uint8_t>(casillero.calidad));
        enviar_uint8(casillero.cantidad);
    }
}

void ProtocoloServidor::enviar_mapa(const MapaDatosDTO& mapa) {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeServidor::MAPA_DATA));
    enviar_string(mapa.nombre);
    enviar_uint16(mapa.ancho_tiles);
    enviar_uint16(mapa.alto_tiles);
    for (const TipoTerreno tile: mapa.terreno) {
        enviar_uint8(static_cast<std::uint8_t>(tile));
    }
    enviar_uint16(static_cast<std::uint16_t>(mapa.objetos.size()));
    for (const ObjetoMapaDTO& objeto: mapa.objetos) {
        enviar_uint8(objeto.tipo);
        enviar_float(objeto.x);
        enviar_float(objeto.y);
    }
}

void ProtocoloServidor::enviar_jugador_creado(const JugadorCreadoMensaje& mensaje) {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeServidor::JUGADOR_CREADO));
    enviar_uint32(mensaje.id_jugador);
    enviar_mapa(mensaje.mapa);
    enviar_inventario_datos(mensaje.inventario);
}