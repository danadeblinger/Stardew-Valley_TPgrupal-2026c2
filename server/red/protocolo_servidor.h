#ifndef PROTOCOLO_SERVIDOR_H
#define PROTOCOLO_SERVIDOR_H

#include <cstdint>
#include <optional>
#include <vector>

#include "common/common_comandos.h"
#include "common/common_dtos.h"
#include "common/common_mensajes.h"
#include "common/common_protocolo.h"
#include "common/common_socket.h"

class ProtocoloServidor: public Protocolo {
private:
    PedidoLobby recibir_pedido_crear();
    PedidoLobby recibir_pedido_unirse();
    TipoComando a_tipo_comando(std::uint8_t valor) const;
    Direccion a_direccion(std::uint8_t valor) const;
    void enviar_partidas(const std::vector<InfoPartida>& partidas);
    void enviar_jugadores(const std::vector<JugadorDTO>& jugadores);
    void enviar_enemigos(const std::vector<EnemigoDTO>& enemigos);
    void enviar_items(const std::vector<ItemDTO>& items);

public:
    explicit ProtocoloServidor(Socket&& socket);
    std::optional<PedidoLobby> recibir_pedido_lobby();
    void enviar_respuesta_lobby(const RespuestaLobby& respuesta);
    std::optional<Accion> recibir_accion();
    void enviar_snapshot(const JuegoSnapshot& snapshot);
};

#endif
