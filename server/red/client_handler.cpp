#include "client_handler.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "common/common_constantes.h"
#include "common/common_liberror.h"
#include "server/lobby/accion_de_jugador.h"

ClientHandler::ClientHandler(Socket&& socket, MonitorLobby& lobby):
        protocolo(std::move(socket)),
        lobby(lobby),
        cola_actualizacion(std::make_shared<ColaActualizacion>(MAX_MENSAJES_PENDIENTES)) {}

void ClientHandler::run() {
    try {
        const std::optional<ResultadoUnion> ingreso = atender_lobby();
        if (ingreso) {
            jugar(ingreso->sala, ingreso->id_jugador);
        }
    } catch (const LibError&) {
        // El cliente se fue por algun corte que no es un
        // error del servidor, entonces se termina este hilo y el servidor sigue
    } catch (...) {
        protocolo.apagar();
        throw;
    }
    protocolo.apagar();
}
std::optional<ResultadoUnion> ClientHandler::atender_lobby() {
    while (should_keep_running()) {
        const std::optional<PedidoLobby> pedido = protocolo.recibir_pedido();
        if (!pedido) {
            return std::nullopt;
        }
        const std::optional<ResultadoUnion> ingreso = atender_pedido(*pedido);
        if (ingreso) {
            return ingreso;
        }
    }
    return std::nullopt;
}

std::optional<ResultadoUnion> ClientHandler::atender_pedido(const PedidoLobby& pedido) {
    switch (pedido.tipo) {
        case OpcodeCS::CREAR_PARTIDA: {
            auto ingreso = responder_ingreso(
                    pedido.tipo,
                    lobby.crear_partida(pedido.nombre_partida, pedido.nombre_personaje,
                                        pedido.estilo_pelo, pedido.max_jugadores,
                                        pedido.nombre_mundo, cola_actualizacion, pedido.ropa));
            es_creador = ingreso.has_value();
            return ingreso;
        }
        case OpcodeCS::UNIRSE:
            return responder_ingreso(
                    pedido.tipo,
                    lobby.unirse_por_codigo(pedido.codigo, pedido.nombre_personaje,
                                            pedido.estilo_pelo, cola_actualizacion, pedido.ropa));
        case OpcodeCS::LISTAR:
            responder_listado(pedido.nombre_personaje);
            return std::nullopt;
        case OpcodeCS::LISTAR_MUNDOS:
            responder_listado_mundos();
            return std::nullopt;
        case OpcodeCS::RETOMAR_PARTIDA: {
            auto ingreso = responder_ingreso(
                    pedido.tipo,
                    lobby.retomar_partida(pedido.id, pedido.nombre_personaje, cola_actualizacion));
            es_creador = ingreso.has_value() &&
                         (ingreso->sala.obtener_info().duenio == pedido.nombre_personaje);
            return ingreso;
        }
        default:
            throw std::invalid_argument("Pedido de lobby desconocido");
    }
}

std::optional<ResultadoUnion> ClientHandler::responder_ingreso(
        OpcodeCS tipo, const std::optional<ResultadoUnion>& ingreso) {
    RespuestaLobby respuesta;
    respuesta.tipo = tipo;
    respuesta.exito = ingreso.has_value();
    if (ingreso) {
        respuesta.id_jugador = ingreso->id_jugador;
    }
    try {
        protocolo.enviar_respuesta_lobby(respuesta);
    } catch (...) {
        if (ingreso) {
            ingreso->sala.quitar_jugador(ingreso->id_jugador);
        }
        throw;
    }
    return ingreso;
}

void ClientHandler::responder_listado(const std::string& nombre_personaje) {
    RespuestaLobby respuesta;
    respuesta.tipo = OpcodeCS::LISTAR;
    respuesta.exito = true;
    respuesta.partidas = lobby.listar(nombre_personaje);
    protocolo.enviar_respuesta_lobby(respuesta);
}

void ClientHandler::responder_listado_mundos() {
    RespuestaLobby respuesta;
    respuesta.tipo = OpcodeCS::LISTAR_MUNDOS;
    respuesta.exito = true;
    respuesta.mundos = lobby.listar_mundos();
    protocolo.enviar_respuesta_lobby(respuesta);
}

void ClientHandler::jugar(Sala& sala, std::uint32_t id_jugador) {
    Emisor emisor(protocolo, *cola_actualizacion);
    emisor.start();  // nace el hilo send
    try {
        recibir_acciones(sala, id_jugador);
    } catch (...) {
        terminar_partida(sala, id_jugador, emisor);
        throw;
    }
    terminar_partida(sala, id_jugador, emisor);
}

void ClientHandler::recibir_acciones(Sala& sala, std::uint32_t id_jugador) {
    while (should_keep_running()) {
        const std::optional<AccionCliente> accion = protocolo.recibir_accion();
        if (!accion) {
            return;
        }
        if (std::holds_alternative<GenerarCodigoMultiplayerMensaje>(*accion)) {
            enviar_codigo(sala);
            continue;
        }
        if (std::holds_alternative<CheatMensaje>(*accion) && !es_creador) {
            rechazar_cheat();
            continue;
        }
        sala.encolar_accion(AccionDeJugador{id_jugador, *accion});
    }
}

void ClientHandler::rechazar_cheat() {
    cola_actualizacion->try_push(MensajeChat{TipoChat::ERROR, EMISOR_ERROR, MSG_CHEAT_SOLO_ADMIN});
}

void ClientHandler::terminar_partida(Sala& sala, std::uint32_t id_jugador, Emisor& emisor) {
    sala.quitar_jugador(id_jugador);  // cierra la cola y despierta al Emisor
    emisor.join();
}

void ClientHandler::enviar_codigo(const Sala& sala) {
    if (!es_creador) {
        cola_actualizacion->try_push(
                MensajeChat{TipoChat::ERROR, EMISOR_ERROR, MSG_CODIGO_SOLO_ADMIN});
        return;
    }
    const auto codigo = lobby.obtener_codigo(sala.obtener_info().id);
    if (codigo) {
        cola_actualizacion->try_push(CodigoMultiplayerMensaje{*codigo});
    }
}

void ClientHandler::matar() {
    stop();
    protocolo.apagar();
}
