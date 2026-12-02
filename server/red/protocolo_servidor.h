#ifndef PROTOCOLO_SERVIDOR_H
#define PROTOCOLO_SERVIDOR_H

#include <optional>
#include <string>
#include <vector>

#include "common/common_dtos.h"
#include "common/common_mensajes.h"
#include "common/common_protocolo.h"
#include "common/common_socket.h"

class ProtocoloServidor: public Protocolo {
private:
    PedidoLobby recibir_pedido_crear();
    PedidoLobby recibir_pedido_unirse();
    PedidoLobby recibir_pedido_listar();
    PedidoLobby recibir_pedido_retomar();
    PedidoLobby recibir_pedido_listar_mundos();
    void enviar_mundos(const std::vector<std::string>& mundos);

    // Metodos auxiliares de envio
    void enviar_partidas(const std::vector<InfoPartida>& partidas);
    void enviar_jugadores(const std::vector<JugadorDTO>& jugadores);
    void enviar(const JuegoSnapshot& snapshot);
    void enviar_mapa(const MapaDatosDTO& mapa);
    void enviar(const CambioMapaMensaje& mensaje);
    void enviar(const JugadorCreadoMensaje& jugador_creado_mensaje);
    void enviar_enemigos(const std::vector<EnemigoDTO>& enemigos);
    void enviar(const MensajeChat& mensaje);
    void enviar_inventario_datos(const InventarioDTO& inventario);
    void enviar(const RegaloRecibidoMensaje& mensaje);
    void enviar(const ResultadoRegaloMensaje& mensaje);
    void enviar(const InventarioActualizadoMensaje& mensaje);
    void enviar(const CofreAbiertoMensaje& mensaje);
    void enviar(const ObjetoAgregadoMensaje& mensaje);
    void enviar(const ObjetoEliminadoMensaje& mensaje);
    void enviar(const ObjetoActualizadoMensaje& mensaje);
    void enviar_proyectiles(const std::vector<ProyectilDTO>& proyectiles);
    void enviar_animales(const std::vector<AnimalDTO>& animales);
    void enviar(const InfoJugadorMensaje& mensaje);
    void enviar(const TerrenoActualizadoMensaje& mensaje);
    void enviar(const AccionRealizadaMensaje& mensaje);
    void enviar(const NotificacionMensaje& mensaje);
    void enviar(const FinDiaMensaje& mensaje);
    void enviar(const CodigoMultiplayerMensaje& mensaje);
    void enviar(const JuegoCompletadoMensaje& mensaje);
    void enviar(const OfrecerDormirMensaje& mensaje);

    // Recibir acciones de juego
    AccionCliente recibir_cuerpo_accion(OpcodeCS opcode);
    AccionCliente recibir_iniciar_movimiento();
    AccionCliente recibir_chat_privado();
    AccionCliente recibir_ofrecer_regalo();
    AccionCliente recibir_responder_regalo();
    AccionCliente recibir_interactuar();
    AccionCliente recibir_depositar_en_cofre();
    AccionCliente recibir_retirar_de_cofre();
    AccionCliente recibir_usar_objeto();
    AccionCliente recibir_comprar();
    AccionCliente recibir_vender();
    AccionCliente recibir_cheat();
    AccionCliente recibir_agregar_al_set();

    Direccion recibir_direccion();

public:
    explicit ProtocoloServidor(Socket&& socket);

    // Lobby
    std::optional<PedidoLobby> recibir_pedido();
    void enviar_respuesta_lobby(const RespuestaLobby& respuesta);

    // Juego
    std::optional<AccionCliente> recibir_accion();
    void enviar_mensaje(const MensajeServidor& mensaje);
};
#endif
