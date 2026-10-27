// client_handler.cpp
#include "client_handler.h"

#include <stdexcept>
#include <utility>

#include "server/lobby/accion_de_jugador.h"

ClientHandler::ClientHandler(Socket&& socket, MonitorLobby& lobby):
    protocolo(std::move(socket)), lobby(lobby) {}

void ClientHandler::run() {
    try {
        const std::optional<ResultadoUnion> resultado = atender_lobby();
        if (resultado) {
            jugar(resultado->sala.get(), resultado->id_jugador);
        }
    } catch (...) {
        protocolo.apagar();
        throw;
    }
    protocolo.apagar();
}

std::optional<ResultadoUnion> ClientHandler::atender_lobby() {
    while (should_keep_running()) {
        const std::optional<PedidoLobby> pedido = protocolo.recibir_pedido_lobby();
        if (!pedido) {
            return std::nullopt; 
        }
        const std::optional<ResultadoUnion> resultado = ejecutar_pedido(*pedido);
        protocolo.enviar_respuesta_lobby(armar_respuesta(*pedido, resultado));
        if (resultado) {
            return resultado;
        }
    }
    return std::nullopt;
}

std::optional<ResultadoUnion> ClientHandler::ejecutar_pedido(const PedidoLobby& pedido) const {
    switch (pedido.tipo) {
        case TipoPedidoLobby::CREAR:
            return lobby.crear_partida(pedido.nombre_partida, pedido.max_jugadores);
        case TipoPedidoLobby::UNIRSE:
            return lobby.unirse(pedido.nombre_partida);
        case TipoPedidoLobby::LISTAR:
            return std::nullopt;
        default:
            throw std::invalid_argument("Pedido de lobby desconocido");
    }
}

RespuestaLobby ClientHandler::armar_respuesta(
        const PedidoLobby& pedido, const std::optional<ResultadoUnion>& resultado) const {
    RespuestaLobby respuesta;
    respuesta.tipo = pedido.tipo;
    if (pedido.tipo == TipoPedidoLobby::LISTAR) {
        respuesta.exito = true;
        respuesta.partidas = lobby.listar();
        return respuesta;
    }
    respuesta.exito = resultado.has_value();
    if (resultado) {
        respuesta.id_jugador = resultado->id_jugador;
    }
    return respuesta;
}

void ClientHandler::jugar(Sala& sala, std::uint32_t id_jugador) {
    try {
        recibir_acciones(sala, id_jugador);
    } catch (...) {
        sala.quitar_jugador();
        throw;
    }
    sala.quitar_jugador();
}

void ClientHandler::recibir_acciones(Sala& sala, std::uint32_t id_jugador) {
    while (should_keep_running()) {
        const std::optional<Accion> accion = protocolo.recibir_accion();
        if (!accion) {
            return; 
        }
        sala.encolar_accion(AccionDeJugador{id_jugador, *accion});
    }
}

void ClientHandler::matar() {
    stop();
    protocolo.apagar();
}
