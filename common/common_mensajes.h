#ifndef COMMON_MENSAJES_H
#define COMMON_MENSAJES_H

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

#include "common_direccion.h"
#include "common_dtos.h"
#include "common_opcodes_protocolo.h"

// Lo que el cliente le manda al servidor

// ---- Lobby ----
struct PedidoLobby {
    OpcodeCS tipo = OpcodeCS::LISTAR;
    uint32_t id = 0;
    std::string nombre_partida;
    std::string nombre_personaje;
    EstiloPelo estilo_pelo = EstiloPelo::LONG;
    ColorRopa ropa{};
    uint8_t max_jugadores = 0;
    uint32_t codigo = 0;
    std::string nombre_mundo;  // solo CREAR_PARTIDA
};

// ---- Juego: lo que arma el cliente para enviar ----
struct IniciarMovimientoMensaje {
    Direccion direccion = Direccion::ARRIBA;
};

struct DetenerMovimientoMensaje {};

struct ChatPublicoMensaje {
    std::string texto;
};

struct ChatPrivadoMensaje {
    std::string destinatario;
    std::string texto;
};

struct OfrecerRegaloMensaje {
    uint32_t id_objetivo = 0;
    uint8_t casillero = 0;
    uint8_t cantidad = 0;
};

struct ResponderRegaloMensaje {
    uint32_t id_objetivo = 0;
    bool es_aceptado = false;
};

struct InteractuarMensaje {
    uint16_t x_tile;
    uint16_t y_tile;
};

struct DepositarEnCofreMensaje {
    uint32_t id_cofre = 0;
    uint8_t casillero = 0;
    uint8_t cantidad = 0;
};

struct RetirarDeCofreMensaje {
    uint32_t id_cofre = 0;
    uint8_t casillero = 0;
    uint8_t cantidad = 0;
};

struct UsarObjetoMensaje {
    uint8_t casillero = 0;
    uint16_t x_tile = 0;
    uint16_t y_tile = 0;
};

struct IniciarDefensaMensaje {
    uint8_t casillero = 0;
};

struct DetenerDefensaMensaje {};


struct ConfirmarFinDiaMensaje {};

struct ConsultarCatalogoMensaje {};

struct ComprarMensaje {
    std::string item;
    uint8_t cantidad = 0;
};
struct VenderMensaje {
    std::string item;
    uint8_t cantidad = 0;
};

struct GenerarCodigoMultiplayerMensaje {};

struct CheatMensaje {
    AccionCheat accion = AccionCheat::AGREGAR;
    ObjetivoCheat objetivo = ObjetivoCheat::ORO;
    uint32_t cantidad = 0;
};

struct AgregarASetMensaje {
    std::string item;
    uint16_t cantidad = 0;
};

struct ConsultarSetMensaje {};

struct DormirMensaje {};

using AccionCliente =
        std::variant<IniciarMovimientoMensaje, DetenerMovimientoMensaje, ChatPublicoMensaje,
                     ChatPrivadoMensaje, OfrecerRegaloMensaje, ResponderRegaloMensaje,
                     InteractuarMensaje, DepositarEnCofreMensaje, RetirarDeCofreMensaje,
                     UsarObjetoMensaje, IniciarDefensaMensaje, DetenerDefensaMensaje,
                     ConfirmarFinDiaMensaje, ConsultarCatalogoMensaje, ComprarMensaje,
                     VenderMensaje, GenerarCodigoMultiplayerMensaje, CheatMensaje,
                     AgregarASetMensaje, ConsultarSetMensaje, DormirMensaje>;


//============================================

// Lo que el servidor le manda a los clientes

// ---- Lobby ----
struct InfoPartida {
    uint32_t id = 0;
    std::string nombre;
    std::string duenio;
    uint8_t jugadores_actuales = 0;
    uint8_t max_jugadores = 0;
    bool es_multiplayer = false;
    EstiloPelo estilo_pelo = EstiloPelo::LONG;
    ColorRopa ropa{};
};

struct RespuestaLobby {
    OpcodeCS tipo = OpcodeCS::LISTAR;  // a qué pedido responde
    bool exito = false;
    uint32_t id_jugador = 0;
    std::vector<InfoPartida> partidas;
    std::vector<std::string> mundos;  // solo LISTAR_MUNDOS
};

// ---- Juego ----
struct JuegoSnapshot {
    uint32_t dia_actual = 0;
    uint8_t hora_actual = 0;
    uint8_t minuto_actual = 0;
    std::vector<JugadorDTO> jugadores;
    std::vector<EnemigoDTO> enemigos;
    std::vector<ProyectilDTO> proyectiles;
    std::vector<AnimalDTO> animales;
};

enum class TipoChat : uint8_t {
    PUBLICO,
    PRIVADO,
    NPC,
    ERROR,
    SISTEMA,
    COMPRA,
    VENTA,
    SET_COMPLETADO
};

struct MensajeChat {
    TipoChat tipo = TipoChat::ERROR;
    std::string emisor;
    std::string texto;
};

struct JugadorCreadoMensaje {
    uint32_t id_jugador = 0;
    MapaDatosDTO mapa;
    InventarioDTO inventario;  // inventario inicial
};

struct InventarioActualizadoMensaje {
    InventarioDTO inventario;
};

struct InfoJugadorMensaje {
    uint32_t id_jugador = 0;
    std::string nombre;
};

struct RegaloRecibidoMensaje {
    uint32_t id_origen = 0;
    TipoObjeto objeto = TipoObjeto::NINGUNO;
    Calidad calidad = Calidad::BASE;
    uint8_t cantidad = 0;
};

struct ResultadoRegaloMensaje {
    bool aceptado = false;
    std::string nombre_destinatario;  // quien respondio el regalo
};

struct CofreAbiertoMensaje {
    CofreDTO cofre;
};

struct ObjetoAgregadoMensaje {
    uint32_t id;
    TipoObjeto tipo_objeto = TipoObjeto::NINGUNO;
    float x;  // en píxeles
    float y;
    EstadoObjeto estado = EstadoObjeto::ETAPA_0;
    Direccion orientacion = Direccion::ARRIBA;  // hacia donde apunta
};

struct ObjetoActualizadoMensaje {
    uint32_t id_objeto;
    EstadoObjeto estado;
};
struct ObjetoEliminadoMensaje {
    uint32_t id_objeto;
};

struct NotificacionMensaje {
    TipoNotificacion notif;
    uint32_t id_objeto;
};

struct TerrenoActualizadoMensaje {
    uint32_t nuevo_id_suelo;
    uint16_t tile_x;
    uint16_t tile_y;
};

struct AccionRealizadaMensaje {
    uint32_t id;           // id del jugador o del enemigo
    AccionAnimada accion;  // ATACAR, DISPARAR, RECIBIR_GOLPE, MORIR, etc.
    Direccion direccion;   // hacia dónde mira (en MORIR/REVIVIR el cliente la ignora)
};

struct FinDiaMensaje {
    std::string motivo;
};

struct CambioMapaMensaje {
    MapaDatosDTO mapa;
    float x;
    float y;
};

struct CodigoMultiplayerMensaje {
    uint32_t codigo;
};

struct JuegoCompletadoMensaje {};

struct OfrecerDormirMensaje {};

using MensajeServidor =
        std::variant<JuegoSnapshot, JugadorCreadoMensaje, InventarioActualizadoMensaje, MensajeChat,
                     InfoJugadorMensaje, RegaloRecibidoMensaje, ResultadoRegaloMensaje,
                     CofreAbiertoMensaje, ObjetoAgregadoMensaje, ObjetoActualizadoMensaje,
                     ObjetoEliminadoMensaje, NotificacionMensaje, TerrenoActualizadoMensaje,
                     AccionRealizadaMensaje, FinDiaMensaje, CambioMapaMensaje,
                     CodigoMultiplayerMensaje, JuegoCompletadoMensaje, OfrecerDormirMensaje>;

#endif
