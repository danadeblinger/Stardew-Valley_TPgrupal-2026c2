#include "protocolo_cliente.h"

#include <cstdint>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

ProtocoloCliente::ProtocoloCliente(Socket&& socket): Protocolo(std::move(socket)) {}

void ProtocoloCliente::enviar_accion(const AccionCliente& accion) {
    if (std::holds_alternative<IniciarMovimientoMensaje>(accion)) {
        enviar_inicio_movimiento(std::get<IniciarMovimientoMensaje>(accion));
    } else if (std::holds_alternative<DetenerMovimientoMensaje>(accion)) {
        enviar_detener_movimiento();
    } else {
        throw std::invalid_argument("Accion de cliente desconocida");
    }
}

void ProtocoloCliente::enviar_inicio_movimiento(const IniciarMovimientoMensaje& mensaje) {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeCS::INICIAR_MOVIMIENTO));
    enviar_uint8(static_cast<std::uint8_t>(mensaje.direccion));
}


void ProtocoloCliente::enviar_detener_movimiento() {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeCS::DETENER_MOVIMIENTO));
}

std::vector<InfoPartida> ProtocoloCliente::recibir_lista_partidas() {
    std::vector<InfoPartida> partidas;
    std::uint16_t cantidad = recibir_uint16();

    for (std::uint16_t i = 0; i < cantidad; i++) {
        InfoPartida partida;
        partida.nombre = recibir_string();
        partida.jugadores_actuales = recibir_uint8();
        partida.max_jugadores = recibir_uint8();
        partidas.push_back(partida);
    }
    return partidas;
}

RespuestaLobby ProtocoloCliente::recibir_respuesta_lobby() {
    const std::uint8_t opcode = recibir_uint8();
    if (opcode != static_cast<std::uint8_t>(OpcodeSC::RESPUESTA_LOBBY)) {
        throw std::runtime_error("Opcode de respuesta de lobby desconocido");
    }
    RespuestaLobby respuesta;
    respuesta.tipo = static_cast<OpcodeCS>(recibir_uint8());
    std::uint8_t resultado = recibir_uint8();

    if (resultado == RESPUESTA_EXITO) {
        respuesta.exito = true;
    } else {
        respuesta.exito = false;
    }

    switch (respuesta.tipo) {
        case OpcodeCS::CREAR_PARTIDA:
            if (respuesta.exito) {
                respuesta.id_jugador = recibir_uint32();
            }
            break;

        case OpcodeCS::UNIRSE:
            if (respuesta.exito) {
                respuesta.id_jugador = recibir_uint32();
            }
            break;

        case OpcodeCS::LISTAR:
            respuesta.partidas = recibir_lista_partidas();
            break;

        default:
            throw std::runtime_error("error: opcode desconocido en la respuesta del lobby");
    }

    return respuesta;
}

void ProtocoloCliente::enviar_pedido(const PedidoLobby& pedido) {
    enviar_uint8(static_cast<std::uint8_t>(pedido.tipo));

    switch (pedido.tipo) {
        case OpcodeCS::CREAR_PARTIDA:
            enviar_string(pedido.nombre_partida);
            enviar_string(pedido.nombre_personaje);
            enviar_uint8(pedido.max_jugadores);
            break;

        case OpcodeCS::UNIRSE:
            enviar_string(pedido.nombre_partida);
            enviar_string(pedido.nombre_personaje);
            break;

        case OpcodeCS::LISTAR:
            break;

        default:
            throw std::runtime_error("error: opcode desconocido en el envio al lobby");
    }
}

std::vector<JugadorDTO> ProtocoloCliente::recibir_jugadores() {
    std::vector<JugadorDTO> jugadores;
    std::uint16_t cantidad = recibir_uint16();

    for (std::uint16_t i = 0; i < cantidad; i++) {
        JugadorDTO jugador;
        jugador.id = recibir_uint32();
        jugador.x = recibir_float();
        jugador.y = recibir_float();
        jugador.dir = static_cast<Direccion>(recibir_uint8());
        jugador.esta_moviendose = recibir_bool();
        jugador.vida = recibir_uint16();
        jugador.energia = recibir_uint16();
        jugador.oro = recibir_uint32();
        jugadores.push_back(jugador);
    }

    return jugadores;
}

std::vector<EnemigoDTO> ProtocoloCliente::recibir_enemigos() {
    std::vector<EnemigoDTO> enemigos;
    const std::uint16_t cantidad = recibir_uint16();
    for (std::uint16_t i = 0; i < cantidad; i++) {
        EnemigoDTO enemigo;
        enemigo.id = recibir_uint32();
        enemigo.tipo = static_cast<TipoEnemigo>(recibir_uint8());
        enemigo.x = recibir_float();
        enemigo.y = recibir_float();
        enemigo.dir = static_cast<Direccion>(recibir_uint8());
        enemigo.esta_moviendose = recibir_bool();
        enemigo.esta_caido = recibir_bool();
        enemigos.push_back(enemigo);
    }
    return enemigos;
}


std::optional<MensajeServidor> ProtocoloCliente::recibir_mensaje() {
    std::optional<OpcodeSC> opcode = intentar_recibir_opcode_sc();
    if (!opcode) {
        return std::nullopt;
    }
    switch (*opcode) {
        case OpcodeSC::SNAPSHOT:
            return recibir_snapshot();
        case OpcodeSC::JUGADOR_CREADO:
            return recibir_jugador_creado();
        case OpcodeSC::INFO_JUGADOR:
            return recibir_info_jugador();
        default:
            throw std::runtime_error("Opcode de servidor desconocido");
    }
}

JuegoSnapshot ProtocoloCliente::recibir_snapshot() {
    JuegoSnapshot snapshot;
    snapshot.jugadores = recibir_jugadores();
    snapshot.enemigos = recibir_enemigos();
    snapshot.proyectiles = recibir_proyectiles();
    return snapshot;
}

JugadorCreadoMensaje ProtocoloCliente::recibir_jugador_creado() {
    JugadorCreadoMensaje mensaje;
    mensaje.id_jugador = recibir_uint32();
    mensaje.mapa = recibir_mapa();
    mensaje.inventario = recibir_inventario();
    return mensaje;
}

MapaDatosDTO ProtocoloCliente::recibir_mapa() {
    MapaDatosDTO mapa;
    mapa.nombre = recibir_string();
    mapa.ancho_tiles = recibir_uint16();
    mapa.alto_tiles = recibir_uint16();
    const std::size_t cantidad_tiles = static_cast<std::size_t>(mapa.ancho_tiles) * mapa.alto_tiles;
    mapa.terreno.reserve(cantidad_tiles);
    for (std::size_t i = 0; i < cantidad_tiles; ++i) {
        mapa.terreno.push_back(static_cast<TipoTerreno>(recibir_uint8()));
    }
    const std::uint16_t cantidad_objetos = recibir_uint16();
    mapa.objetos.reserve(cantidad_objetos);
    for (std::uint16_t i = 0; i < cantidad_objetos; ++i) {
        ObjetoMapaDTO objeto;
        objeto.tipo = static_cast<TipoObstaculo>(recibir_uint8());
        objeto.x = recibir_float();
        objeto.y = recibir_float();
        mapa.objetos.push_back(objeto);
    }
    return mapa;
}

InventarioDTO ProtocoloCliente::recibir_inventario() {
    InventarioDTO inventario;
    inventario.capacidad_maxima = recibir_uint8();
    const std::uint16_t cantidad = recibir_uint16();
    inventario.casilleros.reserve(cantidad);
    for (std::uint16_t i = 0; i < cantidad; ++i) {
        CasilleroDTO casillero;
        casillero.objeto = static_cast<TipoObjeto>(recibir_uint8());
        casillero.calidad = static_cast<Calidad>(recibir_uint8());
        casillero.cantidad = recibir_uint8();
        casillero.esta_vacio = (casillero.cantidad == 0);
        inventario.casilleros.push_back(casillero);
    }
    return inventario;
}

std::vector<ProyectilDTO> ProtocoloCliente::recibir_proyectiles() {
    std::vector<ProyectilDTO> proyectiles;
    const std::uint16_t cantidad = recibir_uint16();
    for (std::uint16_t i = 0; i < cantidad; i++) {
        ProyectilDTO proyectil;
        proyectil.id = recibir_uint32();
        proyectil.tipo = static_cast<TipoLlama>(recibir_uint8());
        proyectil.x = recibir_float();
        proyectil.y = recibir_float();
        proyectiles.push_back(proyectil);
    }
    return proyectiles;
}

InfoJugadorMensaje ProtocoloCliente::recibir_info_jugador() {
    InfoJugadorMensaje mensaje;
    mensaje.id_jugador = recibir_uint32();
    mensaje.nombre = recibir_string();
    return mensaje;
}
