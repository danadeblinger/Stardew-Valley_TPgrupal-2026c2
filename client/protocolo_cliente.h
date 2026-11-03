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

    // Envia un pedido al lobby
    void enviar_pedido_lobby(const PedidoLobby& pedido);

    // Envia el opcode de inicio de movimiento junto con la direccion
    void enviar_inicio_movimiento(const IniciarMovimientoMensaje& mensaje);

    // Envia el opcode para detener el movimiento, sin datos adicionales
    void enviar_detener_movimiento(const DetenerMovimientoMensaje&);
public:
    explicit ProtocoloCliente(Socket&& socket);

    // Envia cualquier mensaje del cliente al servidor
    void enviar_mensaje(const MensajeCliente& mensaje);

    // Recibe un snapshot del servidor
    JuegoSnapshot recibir_snapshot();


    // Recibe la respuesta del lobby
    RespuestaLobby recibir_respuesta_lobby();
};

#endif
