#ifndef PROTOCOLO_SERVIDOR_H
#define PROTOCOLO_SERVIDOR_H

#include <cstdint>
#include <optional>
#include <vector>

#include "common/common_comandos.h"
#include "common/common_dtos.h"
#include "common/common_mensajes.h"
#include "common/common_opcodes_protocolo.h"
#include "common/common_protocolo.h"
#include "common/common_socket.h"

class ProtocoloServidor: public Protocolo {
private:
    
    PedidoLobby recibir_pedido_crear();
    PedidoLobby recibir_pedido_unirse();
    
    // Metodos auxiliares de envio
    void enviar_partidas(const std::vector<InfoPartida>& partidas);
    void enviar_jugadores(const std::vector<JugadorDTO>& jugadores);
    void enviar_snapshot(const JuegoSnapshot& snapshot);
    void enviar_mapa(const MapaDatosDTO& mapa);
    void enviar_jugador_creado(const JugadorCreadoMensaje& jugador_creado_mensaje);
    //void enviar_enemigos(const std::vector<EnemigoDTO>& enemigos);
    //void enviar_items(const std::vector<ObjetoDTO>& items);
    
    void enviar_mensaje_chat(const MensajeChat& mensaje);
    void enviar_inventario_datos(const InventarioDTO& inventario);
    void enviar_regalo_recibido(const RegaloRecibidoMensaje& mensaje);
    void enviar_resultado_regalo(const ResultadoRegaloMensaje& mensaje);
public:
    explicit ProtocoloServidor(Socket&& socket);

    // Lobby
    std::optional<PedidoLobby> recibir_pedido();
    void enviar_respuesta_lobby(const RespuestaLobby& respuesta);

    // Juego
    std::optional<Accion> recibir_accion();
    void enviar_mensaje(const MensajeServidor& mensaje);
};
#endif
