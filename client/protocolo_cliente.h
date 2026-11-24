#ifndef PROTOCOLO_CLIENTE_H
#define PROTOCOLO_CLIENTE_H

#include <optional>
#include <vector>

#include "common/common_dtos.h"
#include "common/common_mensajes.h"
#include "common/common_protocolo.h"

class ProtocoloCliente: public Protocolo {
private:
    std::vector<InfoPartida> recibir_lista_partidas();
    std::vector<JugadorDTO> recibir_jugadores();
    std::vector<EnemigoDTO> recibir_enemigos();
    std::vector<ProyectilDTO> recibir_proyectiles();
    std::vector<AnimalDTO> recibir_animales();

    InfoJugadorMensaje recibir_info_jugador();

    // Recibe un snapshot del servidor
    JuegoSnapshot recibir_snapshot();

    JugadorCreadoMensaje recibir_jugador_creado();

    MapaDatosDTO recibir_mapa();

    CambioMapaMensaje recibir_cambio_mapa();

    InventarioDTO recibir_inventario();

    AccionRealizadaMensaje recibir_accion_realizada();

    ObjetoAgregadoMensaje recibir_objeto_agregado();

    ObjetoActualizadoMensaje recibir_objeto_actualizado();

    TerrenoActualizadoMensaje recibir_terreno_actualizado();

    NotificacionMensaje recibir_notificacion();

    MensajeChat recibir_mensaje_chat();

    CofreAbiertoMensaje recibir_cofre_abierto();

    RegaloRecibidoMensaje recibir_regalo_recibido();

    ResultadoRegaloMensaje recibir_resultado_regalo();

    FinDiaMensaje recibir_fin_dia_mensaje();

    JugadorInconscienteMensaje recibir_jugador_inconsciente_mensaje();

    CodigoMultiplayerMensaje recibir_codigo_multiplayer();
 
    void enviar_usar_objeto(const UsarObjetoMensaje& mensaje);

    // Envia el opcode de inicio de movimiento junto con la direccion
    void enviar_inicio_movimiento(const IniciarMovimientoMensaje& mensaje);

    // Envia el opcode para detener el movimiento, sin datos adicionales
    void enviar_detener_movimiento();

    void enviar_interactuar(const InteractuarMensaje& mensaje);

    void enviar_chat_publico(const ChatPublicoMensaje& mensaje);

    void enviar_chat_privado(const ChatPrivadoMensaje& mensaje);

    void enviar_comprar(const ComprarMensaje& mensaje);

    void enviar_vender(const VenderMensaje& mensaje);

    void enviar_responder_regalo(const ResponderRegaloMensaje& mensaje);

    void enviar_cheat(const CheatMensaje& mensaje);

    void enviar_generar_codigo_multiplayer();

    void enviar_agregar_al_set(const AgregarASetMensaje& mensaje);

    void enviar_depositar_en_cofre(const DepositarEnCofreMensaje& mensaje);

    void enviar_retirar_de_cofre(const RetirarDeCofreMensaje& mensaje);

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
