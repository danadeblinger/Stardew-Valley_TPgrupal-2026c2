#include "protocolo_servidor.h"

#include <stdexcept>
#include <type_traits>
#include <utility>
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
        case OpcodeCS::INTERACTUAR: {
            InteractuarMensaje interactuar;
            interactuar.x_tile = recibir_uint16();
            interactuar.y_tile = recibir_uint16();
            return interactuar;
        }
        case OpcodeCS::DEPOSITAR_EN_COFRE: {
            DepositarEnCofreMensaje deposito;
            deposito.id_cofre = recibir_uint32();
            deposito.casillero = recibir_uint8();
            deposito.cantidad = recibir_uint8();
            return deposito;
        }
        case OpcodeCS::RETIRAR_DE_COFRE: {
            RetirarDeCofreMensaje retiro;
            retiro.id_cofre = recibir_uint32();
            retiro.casillero = recibir_uint8();
            retiro.cantidad = recibir_uint8();
            return retiro;
        }
        case OpcodeCS::USAR_OBJETO: {
            UsarObjetoMensaje usar;
            usar.casillero = recibir_uint8();
            usar.x_tile = recibir_uint16();
            usar.y_tile = recibir_uint16();
            return usar;
        }
        case OpcodeCS::INICIAR_DEFENSA:
            return IniciarDefensaMensaje{recibir_uint8()};

        case OpcodeCS::DETENER_DEFENSA:
            return DetenerDefensaMensaje{};

        case OpcodeCS::CONFIRMAR_FIN_DIA:
            return ConfirmarFinDiaMensaje{};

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
            [this](const auto& m) {
                using T = std::decay_t<decltype(m)>;
                if constexpr (std::is_same_v<T, JuegoSnapshot>) {
                    enviar_snapshot(m);
                } else if constexpr (std::is_same_v<T, JugadorCreadoMensaje>) {
                    enviar_jugador_creado(m);
                } else if constexpr (std::is_same_v<T, InventarioActualizadoMensaje>) {
                    enviar_inventario_actualizado(m);
                } else if constexpr (std::is_same_v<T, MensajeChat>) {
                    enviar_mensaje_chat(m);
                } else if constexpr (std::is_same_v<T, InfoJugadorMensaje>) {
                    enviar_info_jugador(m);
                } else if constexpr (std::is_same_v<T, InfoJugadorMensaje>) {
                    enviar_cambio_mapa(m);
                } else if constexpr (std::is_same_v<T, RegaloRecibidoMensaje>) {
                    enviar_regalo_recibido(m);
                } else if constexpr (std::is_same_v<T, ResultadoRegaloMensaje>) {
                    enviar_resultado_regalo(m);
                } else if constexpr (std::is_same_v<T, CofreAbiertoMensaje>) {
                    enviar_cofre_abierto(m);
                } else if constexpr (std::is_same_v<T, ObjetoAgregadoMensaje>) {
                    enviar_objeto_agregado(m);
                } else if constexpr (std::is_same_v<T, ObjetoActualizadoMensaje>) {
                    enviar_objeto_actualizado(m);
                } else if constexpr (std::is_same_v<T, ObjetoEliminadoMensaje>) {
                    enviar_objeto_eliminado(m);
                } else if constexpr (std::is_same_v<T, TerrenoActualizadoMensaje>) {
                    enviar_terreno_actualizado(m);
                } else if constexpr (std::is_same_v<T, JugadorInconscienteMensaje>){
                    enviar_jugador_inconsciente(m);
                } else if constexpr (std::is_same_v<T, AccionRealizadaMensaje>) {
                    enviar_accion_realizada(m);
                } else if constexpr (std::is_same_v<T, NotificacionMensaje>) {
                    enviar_notificacion(m);
                } else if constexpr (std::is_same_v<T, FinDiaMensaje>) {
                    enviar_fin_dia(m);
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
        enviar_uint16(jugador.vida);
        enviar_uint16(jugador.energia);
        enviar_uint32(jugador.oro);
        enviar_uint16(jugador.vida_maxima);
        enviar_uint16(jugador.energia_maxima);
    }
}
void ProtocoloServidor::enviar_enemigos(const std::vector<EnemigoDTO>& enemigos) {
    enviar_uint16(static_cast<std::uint16_t>(enemigos.size()));
    for (const EnemigoDTO& enemigo: enemigos) {
        enviar_uint32(enemigo.id);
        enviar_uint8(static_cast<std::uint8_t>(enemigo.tipo));
        enviar_float(enemigo.x);
        enviar_float(enemigo.y);
        enviar_uint8(static_cast<std::uint8_t>(enemigo.dir));
        enviar_bool(enemigo.esta_moviendose);
        enviar_bool(enemigo.esta_caido);
    }
}


void ProtocoloServidor::enviar_proyectiles(const std::vector<ProyectilDTO>& proyectiles) {
    enviar_uint16(static_cast<std::uint16_t>(proyectiles.size()));
    for (const ProyectilDTO& proyectil: proyectiles) {
        enviar_uint32(proyectil.id);
        enviar_uint8(static_cast<std::uint8_t>(proyectil.tipo));
        enviar_float(proyectil.x);
        enviar_float(proyectil.y);
    }
}
void ProtocoloServidor::enviar_animales(const std::vector<AnimalDTO>& animales) {
    enviar_uint16(static_cast<std::uint16_t>(animales.size()));
    for (const AnimalDTO& animal: animales) {
        enviar_uint32(animal.id);
        enviar_float(animal.x);
        enviar_float(animal.y);
        enviar_uint8(static_cast<std::uint8_t>(animal.dir));
        enviar_bool(animal.esta_moviendose);
    }
}

void ProtocoloServidor::enviar_snapshot(const JuegoSnapshot& snapshot) {
    enviar_opcode_sc(OpcodeSC::SNAPSHOT);
    enviar_uint32(snapshot.dia_actual);
    enviar_uint8(snapshot.hora_actual);
    enviar_jugadores(snapshot.jugadores);
    enviar_enemigos(snapshot.enemigos);
    enviar_proyectiles(snapshot.proyectiles);
    enviar_animales(snapshot.animales);
}


void ProtocoloServidor::enviar_inventario_datos(const InventarioDTO& inventario) {
    enviar_uint8(inventario.capacidad_maxima);
    enviar_uint16(static_cast<std::uint16_t>(inventario.casilleros.size()));
    for (const auto& casillero: inventario.casilleros) {
        enviar_uint8(static_cast<std::uint8_t>(casillero.objeto));
        enviar_uint8(static_cast<std::uint8_t>(casillero.calidad));
        enviar_uint8(casillero.cantidad);
    }
}

void ProtocoloServidor::enviar_mapa(const MapaDatosDTO& mapa) {
    enviar_string(mapa.nombre);
    enviar_uint16(mapa.ancho_tiles);
    enviar_uint16(mapa.alto_tiles);

    // Enviamos la capa de suelo
    enviar_uint32(static_cast<std::uint32_t>(mapa.suelo.size()));
    for (const std::uint32_t id_suelo: mapa.suelo) {
        enviar_uint32(id_suelo);
    }
    
    enviar_uint32(static_cast<std::uint32_t>(mapa.suelo_detalles.size()));
    for (const std::uint32_t id_decoracion : mapa.suelo_detalles) {
        enviar_uint32(id_decoracion);
    }
    // Enviamos la capa de decoracion
    enviar_uint32(static_cast<std::uint32_t>(mapa.decoracion.size()));
    for (const std::uint32_t id_decoracion: mapa.decoracion) {
        enviar_uint32(id_decoracion);
    }

    // Enviamos la capa de techos/copas
    enviar_uint32(static_cast<std::uint32_t>(mapa.techo.size()));
    for (const std::uint32_t id_techo: mapa.techo) {
        enviar_uint32(id_techo);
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

void ProtocoloServidor::enviar_info_jugador(const InfoJugadorMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::INFO_JUGADOR);
    enviar_uint32(mensaje.id_jugador);
    enviar_string(mensaje.nombre);
}

void ProtocoloServidor::enviar_cambio_mapa(const CambioMapaMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::CAMBIO_MAPA);
    enviar_mapa(mensaje.mapa);
    enviar_float(mensaje.x);
    enviar_float(mensaje.y);
}
void ProtocoloServidor::enviar_cofre_abierto(const CofreAbiertoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::INVENTARIO_COFRE);
    enviar_uint32(mensaje.cofre.id);
    enviar_inventario_datos(mensaje.cofre.inventario);
}

void ProtocoloServidor::enviar_objeto_agregado(const ObjetoAgregadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::OBJETO_AGREGADO);
    enviar_uint32(mensaje.id);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.tipo_objeto));
    enviar_float(mensaje.x);
    enviar_float(mensaje.y);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.estado));
}

void ProtocoloServidor::enviar_objeto_actualizado(const ObjetoActualizadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::OBJETO_ACTUALIZADO);
    enviar_uint32(mensaje.id_objeto);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.estado));
}

void ProtocoloServidor::enviar_objeto_eliminado(const ObjetoEliminadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::OBJETO_ELIMINADO);
    enviar_uint32(mensaje.id_objeto);
}

void ProtocoloServidor::enviar_terreno_actualizado(const TerrenoActualizadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::TERRENO_ACTUALIZADO);
    enviar_uint32(mensaje.nuevo_id_suelo);
    enviar_uint16(mensaje.tile_x);
    enviar_uint16(mensaje.tile_y);
}
void ProtocoloServidor::enviar_jugador_inconsciente(const JugadorInconscienteMensaje&/* mensaje*/) {
    enviar_opcode_sc(OpcodeSC::JUGADOR_INCONSCIENTE);
    
}
void ProtocoloServidor::enviar_accion_realizada(const AccionRealizadaMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::ACCION_REALIZADA);
    enviar_uint32(mensaje.id);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.accion));
    enviar_uint8(static_cast<std::uint8_t>(mensaje.direccion));
}

void ProtocoloServidor::enviar_notificacion(const NotificacionMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::NOTIFICACION);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.notif));
    enviar_uint32(mensaje.id_objeto);
}

void ProtocoloServidor::enviar_fin_dia(const FinDiaMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::FIN_DIA);
    enviar_string(mensaje.motivo);
}
