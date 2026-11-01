#ifndef PROTOCOLO_CLIENTE_H
#define PROTOCOLO_CLIENTE_H

#include "common/common_protocolo.h"
#include "common/common_mensajes.h"
#include "common/common_dtos.h"

#include <vector>

class ProtocoloCliente : public Protocolo {
private:
    std::uint32_t recibir_id_jugador();
    std::vector<InfoPartida> recibir_lista_partidas();
    std::vector<JugadorDTO> recibir_jugadores();
    std::vector<EnemigoDTO> recibir_enemigos();
    std::vector<ObjetoDTO> recibir_items();
public:
    explicit ProtocoloCliente(Socket&& socket);

    // Envía una acción de movimiento al servidor.
    void enviar_accion(const Accion& accion);

    // Recibe un snapshot del servidor.
    JuegoSnapshot recibir_snapshot();

    // Envía un pedido al lobby.
    void enviar_pedido_lobby(const PedidoLobby& pedido);

    // Recibe la respuesta del lobby.
    RespuestaLobby recibir_respuesta_lobby();
};

#endif
