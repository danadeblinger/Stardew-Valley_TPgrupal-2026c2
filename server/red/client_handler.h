// client_handler.h
#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include <cstdint>
#include <optional>

#include "common/common_mensajes.h"
#include "common/common_socket.h"
#include "common/common_thread.h"
#include "protocolo_servidor.h"
#include "server/lobby/monitor_lobby.h"
#include "server/lobby/resultado_union.h"
#include "server/lobby/sala.h"

class ClientHandler: public Thread {
private:
    ProtocoloServidor protocolo;
    MonitorLobby& lobby;

    void run() override;

    std::optional<ResultadoUnion> atender_lobby();
    std::optional<ResultadoUnion> ejecutar_pedido(const PedidoLobby& pedido) const;
    RespuestaLobby armar_respuesta(const PedidoLobby& pedido,
        const std::optional<ResultadoUnion>& resultado) const;

    void jugar(Sala& sala, std::uint32_t id_jugador);
    void recibir_acciones(Sala& sala, std::uint32_t id_jugador);

public:
    ClientHandler(Socket&& socket, MonitorLobby& lobby);
    void matar();
};

#endif
