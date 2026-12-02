#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <variant>

#include "common/common_mensajes.h"
#include "common/common_socket.h"
#include "common/common_thread.h"
#include "server/lobby/cola_actualizacion.h"
#include "server/lobby/monitor_lobby.h"
#include "server/lobby/resultado_union.h"
#include "server/lobby/sala.h"

#include "emisor.h"
#include "protocolo_servidor.h"

class ClientHandler: public Thread {
private:
    ProtocoloServidor protocolo;
    MonitorLobby& lobby;
    ColaActualizacionPtr cola_actualizacion;
    bool es_creador = false;  // Si es creador de una partida

    void run() override;

    std::optional<ResultadoUnion> atender_lobby();
    std::optional<ResultadoUnion> atender_pedido(const PedidoLobby& pedido);
    std::optional<ResultadoUnion> responder_ingreso(OpcodeCS tipo,
                                                    const std::optional<ResultadoUnion>& ingreso);

    void responder_listado(const std::string& nombre_personaje);
    void responder_listado_mundos();
    void jugar(Sala& sala, std::uint32_t id_jugador);
    void recibir_acciones(Sala& sala, std::uint32_t id_jugador);
    void terminar_partida(Sala& sala, std::uint32_t id_jugador, Emisor& emisor);
    void rechazar_cheat();
    void enviar_codigo(const Sala& sala);

public:
    ClientHandler(Socket&& socket, MonitorLobby& lobby);
    void matar();
};

#endif
