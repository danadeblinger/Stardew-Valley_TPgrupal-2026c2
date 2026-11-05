#ifndef PROTOCOLO_CLIENTE_H
#define PROTOCOLO_CLIENTE_H

#include "common/common_protocolo.h"
#include "common/common_mensajes.h"
#include "common/common_dtos.h"

#include <vector>
#include <optional>

class ProtocoloCliente : public Protocolo {
private:
    std::vector<InfoPartida> recibir_lista_partidas();
    std::vector<JugadorDTO> recibir_jugadores();
    std::vector<EnemigoDTO> recibir_enemigos();
    std::vector<ObjetoDTO> recibir_items();

    // Recibe un snapshot del servidor
    JuegoSnapshot recibir_snapshot();

    JugadorCreadoMensaje recibir_jugador_creado();

    MapaDatosDTO recibir_mapa();

    InventarioDTO recibir_inventario();

    // Envia el opcode de inicio de movimiento junto con la direccion
    void enviar_inicio_movimiento(const IniciarMovimientoMensaje& mensaje);

    // Envia el opcode para detener el movimiento, sin datos adicionales
    void enviar_detener_movimiento();
public:
    explicit ProtocoloCliente(Socket&& socket);

    // lobby
    void enviar_pedido(const PedidoLobby& pedido);
    RespuestaLobby recibir_respuesta_lobby();

    // juego
    void enviar_accion(const AccionCliente& accion);
    // nullopt si el servidor cerro la conexion
    std::optional<MensajeServidor> recibir_mensaje();

};

#endif
