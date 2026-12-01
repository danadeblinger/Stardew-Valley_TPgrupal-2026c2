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
    std::vector<std::string> recibir_lista_mundos();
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

    CodigoMultiplayerMensaje recibir_codigo_multiplayer();
 
    void enviar(const IniciarMovimientoMensaje& mensaje);

    void enviar(const DetenerMovimientoMensaje& mensaje);
    
    void enviar(const UsarObjetoMensaje& mensaje);
    
    void enviar(const IniciarDefensaMensaje& mensaje);
    
    void enviar(const DetenerDefensaMensaje& mensaje);
    
    void enviar(const ConfirmarFinDiaMensaje& mensaje);
    
    void enviar(const InteractuarMensaje& mensaje);
    
    void enviar(const ChatPublicoMensaje& mensaje);
    
    void enviar(const ChatPrivadoMensaje& mensaje);
    
    void enviar(const ConsultarCatalogoMensaje& mensaje);
    
    void enviar(const ComprarMensaje& mensaje);
    
    void enviar(const VenderMensaje& mensaje);
    
    void enviar(const OfrecerRegaloMensaje& mensaje);

    void enviar(const ResponderRegaloMensaje& mensaje);
    
    void enviar(const GenerarCodigoMultiplayerMensaje& mensaje);
    
    void enviar(const CheatMensaje& mensaje);
    
    void enviar(const AgregarASetMensaje& mensaje);
    
    void enviar(const ConsultarSetMensaje& mensaje);
    
    void enviar(const DormirMensaje& mensaje);
    
    void enviar(const DepositarEnCofreMensaje& mensaje);
    
    void enviar(const RetirarDeCofreMensaje& mensaje);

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
