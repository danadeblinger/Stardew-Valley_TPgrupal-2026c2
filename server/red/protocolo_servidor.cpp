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
    pedido.tipo = OpcodeCS::CREAR_PARTIDA;
    pedido.nombre_partida = recibir_string();
    pedido.nombre_personaje = recibir_string();
    pedido.max_jugadores = recibir_uint8();
    return pedido;
}

PedidoLobby ProtocoloServidor::recibir_pedido_unirse() {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::UNIRSE;
    pedido.nombre_partida = recibir_string();
    pedido.nombre_personaje = recibir_string();
    return pedido;
}

std::optional<PedidoLobby> ProtocoloServidor::recibir_pedido() {
    const std::optional<OpcodeCS> opcode = intentar_recibir_opcode_cs();
    if (!opcode) {
        return std::nullopt;
    }

    switch (*opcode) {
        case OpcodeCS::CREAR_PARTIDA:
            return recibir_pedido_crear();
        case OpcodeCS::UNIRSE:
            return recibir_pedido_unirse();
        case OpcodeCS::LISTAR: {
            PedidoLobby pedido;
            pedido.tipo = OpcodeCS::LISTAR;
            return pedido;
        }
        default:
            throw std::invalid_argument("Opcode de lobby desconocido recibido del cliente");
    }
}

// --------------------------------
// RECEPCIÓN DE ACCIONES DE JUEGO 
// --------------------------------

std::optional<AccionCliente> ProtocoloServidor::recibir_accion() {
    const std::optional<OpcodeCS> opcode = intentar_recibir_opcode_cs();
    if (!opcode) {
        return std::nullopt;
    }

    switch (*opcode) {
        case OpcodeCS::INICIAR_MOVIMIENTO:
            return IniciarMovimientoMensaje{static_cast<Direccion>(recibir_uint8())};

        case OpcodeCS::DETENER_MOVIMIENTO:
            return DetenerMovimientoMensaje{};

        case OpcodeCS::CHAT_PUBLICO:
            return ChatPublicoMensaje{recibir_string()};

        case OpcodeCS::CHAT_PRIVADO: {
            ChatPrivadoMensaje chat;
            chat.destinatario = recibir_string();
            chat.texto = recibir_string();
            return chat;
        }
        case OpcodeCS::OFRECER_REGALO: {
            OfrecerRegaloMensaje regalo;
            regalo.id_objetivo = recibir_uint32();
            regalo.casillero = recibir_uint8();
            regalo.cantidad = recibir_uint8();
            return regalo;
        }
        case OpcodeCS::RESPONDER_REGALO: {
            ResponderRegaloMensaje respuesta;
            respuesta.id_objetivo = recibir_uint32();
            respuesta.es_aceptado = recibir_bool();
            return respuesta;
        }
        default:
            throw std::invalid_argument("Opcode de accion de juego desconocido recibido");
    }
}

// -------------------------------
// ENVIO DE RESPUESTAS Y MENSAJES 
// -------------------------------

void ProtocoloServidor::enviar_respuesta_lobby(const RespuestaLobby& respuesta) {
    enviar_opcode_sc(OpcodeSC::RESPUESTA_LOBBY);
    enviar_uint8(static_cast<std::uint8_t>(respuesta.tipo));
    enviar_uint8(respuesta.exito ? RESPUESTA_EXITO : RESPUESTA_ERROR);
    
    // Dependiendo del tipo de pedido, enviamos su payload correspondiente
    if (respuesta.tipo == OpcodeCS::CREAR_PARTIDA || respuesta.tipo == OpcodeCS::UNIRSE) {
        if (respuesta.exito) {
            enviar_uint32(respuesta.id_jugador);
        }
    } else if (respuesta.tipo == OpcodeCS::LISTAR) {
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
            } else if constexpr (std::is_same_v<T, MensajeChat>) {
                this->enviar_mensaje_chat(respuesta);
            } else if constexpr (std::is_same_v<T, RegaloRecibidoMensaje>) {
                this->enviar_regalo_recibido(respuesta);
            } else if constexpr (std::is_same_v<T, ResultadoRegaloMensaje>) {
                this->enviar_resultado_regalo(respuesta);
            } else if constexpr (std::is_same_v<T, InventarioActualizadoMensaje>) {
                this->enviar_inventario_datos(respuesta.inventario);
        }
    }
        ,mensaje);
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

void ProtocoloServidor::enviar_enemigos(const std::vector<EnemigoDTO>& enemigos) {
    enviar_uint16(static_cast<std::uint16_t>(enemigos.size()));
    for (const EnemigoDTO& enemigo: enemigos) {
        enviar_uint32(enemigo.id);
        enviar_float(enemigo.x);
        enviar_float(enemigo.y);
    }
}

void ProtocoloServidor::enviar_items(const std::vector<ObjetoDTO>& items) {
    enviar_uint16(static_cast<std::uint16_t>(items.size()));
    for (const ObjetoDTO& item: items) {
        enviar_uint32(item.id);
        enviar_uint8(static_cast<std::uint8_t>(item.tipo));
        enviar_float(item.x);
        enviar_float(item.y);
    }
}


void ProtocoloServidor::enviar_snapshot(const JuegoSnapshot& snapshot) {
    enviar_opcode_sc(OpcodeSC::SNAPSHOT);
    enviar_jugadores(snapshot.jugadores);
    enviar_enemigos(snapshot.enemigos);
    enviar_items(snapshot.items);
}

void ProtocoloServidor::enviar_inventario_datos(const InventarioDTO& inventario) {
    enviar_uint8(inventario.capacidad_maxima);
    enviar_uint16(static_cast<std::uint16_t>(inventario.casilleros.size()));
    for (const auto& casillero : inventario.casilleros) {
        enviar_uint8(static_cast<std::uint8_t>(casillero.objeto));
        enviar_uint8(static_cast<std::uint8_t>(casillero.calidad));
        enviar_uint8(casillero.cantidad);
    }
}

void ProtocoloServidor::enviar_mapa(const MapaDatosDTO& mapa) {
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
    enviar_opcode_sc(OpcodeSC::JUGADOR_CREADO);
    enviar_uint32(mensaje.id_jugador);
    enviar_mapa(mensaje.mapa);
    enviar_inventario_datos(mensaje.inventario);
}

void ProtocoloServidor::enviar_mensaje_chat(const MensajeChat& mensaje) {
    enviar_opcode_sc(OpcodeSC::MENSAJE_CHAT);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.tipo));
    enviar_string(mensaje.emisor);
    enviar_string(mensaje.texto);
}

void ProtocoloServidor::enviar_regalo_recibido(const RegaloRecibidoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::REGALO_RECIBIDO);
    enviar_uint32(mensaje.id_origen);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.objeto));
    enviar_uint8(static_cast<std::uint8_t>(mensaje.calidad));
    enviar_uint8(mensaje.cantidad);
}

void ProtocoloServidor::enviar_resultado_regalo(const ResultadoRegaloMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::RESULTADO_REGALO);
    enviar_bool(mensaje.aceptado);
    enviar_string(mensaje.nombre_destinatario);
}

 void ProtocoloServidor::enviar_inventario_actualizado(const InventarioActualizadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::INVENTARIO_ACTUALIZACION);
    enviar_inventario_datos(mensaje.inventario);
 }