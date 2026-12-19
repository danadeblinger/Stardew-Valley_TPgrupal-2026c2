#include "protocolo_servidor.h"

#include <stdexcept>
#include <string>
#include <utility>
#include <variant>

#include "common/common_constantes.h"

ProtocoloServidor::ProtocoloServidor(Socket&& socket): Protocolo(std::move(socket)) {}

// ------------------------
// RECEPCIÓN DE LOBBY
// ------------------------

PedidoLobby ProtocoloServidor::recibir_pedido_crear() {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::CREAR_PARTIDA;
    pedido.nombre_partida = recibir_string();
    pedido.nombre_personaje = recibir_string();
    const std::uint8_t pelo = recibir_uint8();
    pedido.estilo_pelo =
            (pelo < CANTIDAD_ESTILOS_PELO) ? static_cast<EstiloPelo>(pelo) : EstiloPelo::LONG;
    pedido.ropa.remera = ColorRopa::validar(recibir_uint8());
    pedido.ropa.pantalon = ColorRopa::validar(recibir_uint8());
    pedido.max_jugadores = recibir_uint8();
    pedido.nombre_mundo = recibir_string();
    return pedido;
}

PedidoLobby ProtocoloServidor::recibir_pedido_unirse() {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::UNIRSE;
    pedido.codigo = recibir_uint32();
    pedido.nombre_personaje = recibir_string();
    const std::uint8_t pelo = recibir_uint8();
    pedido.estilo_pelo =
            (pelo < CANTIDAD_ESTILOS_PELO) ? static_cast<EstiloPelo>(pelo) : EstiloPelo::LONG;
    pedido.ropa.remera = ColorRopa::validar(recibir_uint8());
    pedido.ropa.pantalon = ColorRopa::validar(recibir_uint8());
    return pedido;
}

PedidoLobby ProtocoloServidor::recibir_pedido_listar() {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::LISTAR;
    pedido.nombre_personaje = recibir_string();
    return pedido;
}

PedidoLobby ProtocoloServidor::recibir_pedido_listar_mundos() {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::LISTAR_MUNDOS;
    return pedido;
}

PedidoLobby ProtocoloServidor::recibir_pedido_retomar() {
    PedidoLobby pedido;
    pedido.tipo = OpcodeCS::RETOMAR_PARTIDA;
    pedido.id = recibir_uint32();
    pedido.nombre_personaje = recibir_string();
    return pedido;
}

std::optional<PedidoLobby> ProtocoloServidor::recibir_pedido() {
    const std::optional<OpcodeCS> opcode = intentar_recibir_opcode_cs();
    if (!opcode) {
        return std::nullopt;
    }

    switch (*opcode) {
        case OpcodeCS::CREAR_PARTIDA:
            return recibir_pedido_crear();
        case OpcodeCS::UNIRSE:
            return recibir_pedido_unirse();
        case OpcodeCS::LISTAR:
            return recibir_pedido_listar();
        case OpcodeCS::RETOMAR_PARTIDA:
            return recibir_pedido_retomar();
        case OpcodeCS::LISTAR_MUNDOS:
            return recibir_pedido_listar_mundos();
        default:
            throw std::invalid_argument("Opcode de lobby desconocido recibido del cliente");
    }
}

// --------------------------------
// RECEPCIÓN DE ACCIONES DE JUEGO
// --------------------------------

std::optional<AccionCliente> ProtocoloServidor::recibir_accion() {
    const std::optional<OpcodeCS> opcode = intentar_recibir_opcode_cs();
    if (!opcode) {
        return std::nullopt;
    }
    return recibir_cuerpo_accion(*opcode);
}

AccionCliente ProtocoloServidor::recibir_cuerpo_accion(OpcodeCS opcode) {
    switch (opcode) {
        case OpcodeCS::INICIAR_MOVIMIENTO:
            return recibir_iniciar_movimiento();
        case OpcodeCS::DETENER_MOVIMIENTO:
            return DetenerMovimientoMensaje{};
        case OpcodeCS::CHAT_PUBLICO:
            return ChatPublicoMensaje{recibir_string()};
        case OpcodeCS::CHAT_PRIVADO:
            return recibir_chat_privado();
        case OpcodeCS::OFRECER_REGALO:
            return recibir_ofrecer_regalo();
        case OpcodeCS::RESPONDER_REGALO:
            return recibir_responder_regalo();
        case OpcodeCS::INTERACTUAR:
            return recibir_interactuar();
        case OpcodeCS::DEPOSITAR_EN_COFRE:
            return recibir_depositar_en_cofre();
        case OpcodeCS::RETIRAR_DE_COFRE:
            return recibir_retirar_de_cofre();
        case OpcodeCS::USAR_OBJETO:
            return recibir_usar_objeto();
        case OpcodeCS::INICIAR_DEFENSA:
            return IniciarDefensaMensaje{recibir_uint8()};
        case OpcodeCS::DETENER_DEFENSA:
            return DetenerDefensaMensaje{};
        case OpcodeCS::CONFIRMAR_FIN_DIA:
            return ConfirmarFinDiaMensaje{};
        case OpcodeCS::CONSULTAR_CATALOGO:
            return ConsultarCatalogoMensaje{};
        case OpcodeCS::COMPRAR:
            return recibir_comprar();
        case OpcodeCS::VENDER:
            return recibir_vender();
        case OpcodeCS::PEDIR_CODIGO_MULTIPLAYER:
            return GenerarCodigoMultiplayerMensaje{};
        case OpcodeCS::CHEAT:
            return recibir_cheat();
        case OpcodeCS::AGREGAR_AL_SET:
            return recibir_agregar_al_set();
        case OpcodeCS::CONSULTAR_SET:
            return ConsultarSetMensaje{};
        case OpcodeCS::DORMIR:
            return DormirMensaje{};
        default:
            throw std::invalid_argument("Opcode de accion de juego desconocido recibido");
    }
}

AccionCliente ProtocoloServidor::recibir_iniciar_movimiento() {
    return IniciarMovimientoMensaje{recibir_direccion()};
}

AccionCliente ProtocoloServidor::recibir_chat_privado() {
    ChatPrivadoMensaje chat;
    chat.destinatario = recibir_string();
    chat.texto = recibir_string();
    return chat;
}

AccionCliente ProtocoloServidor::recibir_ofrecer_regalo() {
    OfrecerRegaloMensaje regalo;
    regalo.id_objetivo = recibir_uint32();
    regalo.casillero = recibir_uint8();
    regalo.cantidad = recibir_uint8();
    return regalo;
}

AccionCliente ProtocoloServidor::recibir_responder_regalo() {
    ResponderRegaloMensaje respuesta;
    respuesta.id_objetivo = recibir_uint32();
    respuesta.es_aceptado = recibir_bool();
    return respuesta;
}

AccionCliente ProtocoloServidor::recibir_interactuar() {
    InteractuarMensaje interactuar;
    interactuar.x_tile = recibir_uint16();
    interactuar.y_tile = recibir_uint16();
    return interactuar;
}

AccionCliente ProtocoloServidor::recibir_depositar_en_cofre() {
    DepositarEnCofreMensaje deposito;
    deposito.id_cofre = recibir_uint32();
    deposito.casillero = recibir_uint8();
    deposito.cantidad = recibir_uint8();
    return deposito;
}

AccionCliente ProtocoloServidor::recibir_retirar_de_cofre() {
    RetirarDeCofreMensaje retiro;
    retiro.id_cofre = recibir_uint32();
    retiro.casillero = recibir_uint8();
    retiro.cantidad = recibir_uint8();
    return retiro;
}

AccionCliente ProtocoloServidor::recibir_usar_objeto() {
    UsarObjetoMensaje usar;
    usar.casillero = recibir_uint8();
    usar.x_tile = recibir_uint16();
    usar.y_tile = recibir_uint16();
    return usar;
}

AccionCliente ProtocoloServidor::recibir_comprar() {
    ComprarMensaje compra;
    compra.item = recibir_string();
    compra.cantidad = recibir_uint8();
    return compra;
}

AccionCliente ProtocoloServidor::recibir_vender() {
    VenderMensaje venta;
    venta.item = recibir_string();
    venta.cantidad = recibir_uint8();
    return venta;
}

AccionCliente ProtocoloServidor::recibir_cheat() {
    const std::uint8_t accion = recibir_uint8();
    const std::uint8_t objetivo = recibir_uint8();

    if (accion > static_cast<std::uint8_t>(AccionCheat::CUIDAR) ||
        objetivo > static_cast<std::uint8_t>(ObjetivoCheat::DIA)) {
        throw std::invalid_argument("Cheat invalido recibido del cliente");
    }

    CheatMensaje cheat;
    cheat.accion = static_cast<AccionCheat>(accion);
    cheat.objetivo = static_cast<ObjetivoCheat>(objetivo);
    cheat.cantidad = recibir_uint32();
    return cheat;
}

AccionCliente ProtocoloServidor::recibir_agregar_al_set() {
    AgregarASetMensaje agregado;
    agregado.item = recibir_string();
    agregado.cantidad = recibir_uint16();
    return agregado;
}

Direccion ProtocoloServidor::recibir_direccion() {
    const uint8_t valor = recibir_uint8();
    switch (static_cast<Direccion>(valor)) {
        case Direccion::ARRIBA:
        case Direccion::ABAJO:
        case Direccion::IZQUIERDA:
        case Direccion::DERECHA:
            return static_cast<Direccion>(valor);
        default:
            throw std::runtime_error("Direccion invalida recibida del cliente");
    }
}

// -------------------------------
// ENVIO DE RESPUESTAS Y MENSAJES
// -------------------------------

void ProtocoloServidor::enviar_respuesta_lobby(const RespuestaLobby& respuesta) {
    enviar_opcode_sc(OpcodeSC::RESPUESTA_LOBBY);
    enviar_uint8(static_cast<std::uint8_t>(respuesta.tipo));
    enviar_uint8(respuesta.exito ? RESPUESTA_EXITO : RESPUESTA_ERROR);

    if (respuesta.tipo == OpcodeCS::CREAR_PARTIDA || respuesta.tipo == OpcodeCS::UNIRSE ||
        respuesta.tipo == OpcodeCS::RETOMAR_PARTIDA) {
        if (respuesta.exito) {
            enviar_uint32(respuesta.id_jugador);
        }
    } else if (respuesta.tipo == OpcodeCS::LISTAR) {
        enviar_partidas(respuesta.partidas);
    } else if (respuesta.tipo == OpcodeCS::LISTAR_MUNDOS) {
        enviar_mundos(respuesta.mundos);
    }
}

void ProtocoloServidor::enviar_mensaje(const MensajeServidor& mensaje) {
    // el compilador elige enviar(const X&) según el tipo guardado en el variant
    std::visit([this](const auto& contenido) { enviar(contenido); }, mensaje);
}

void ProtocoloServidor::enviar_partidas(const std::vector<InfoPartida>& partidas) {
    enviar_uint16(static_cast<std::uint16_t>(partidas.size()));
    for (const InfoPartida& partida: partidas) {
        enviar_uint32(partida.id);
        enviar_string(partida.nombre);
        enviar_string(partida.duenio);
        enviar_uint8(partida.jugadores_actuales);
        enviar_uint8(partida.max_jugadores);
        enviar_bool(partida.es_multiplayer);
        enviar_uint8(static_cast<std::uint8_t>(partida.estilo_pelo));
        enviar_uint8(partida.ropa.remera);
        enviar_uint8(partida.ropa.pantalon);
    }
}

void ProtocoloServidor::enviar_mundos(const std::vector<std::string>& mundos) {
    enviar_uint16(static_cast<std::uint16_t>(mundos.size()));
    for (const std::string& mundo: mundos) {
        enviar_string(mundo);
    }
}

void ProtocoloServidor::enviar_jugadores(const std::vector<JugadorDTO>& jugadores) {
    enviar_uint16(static_cast<std::uint16_t>(jugadores.size()));
    for (const JugadorDTO& jugador: jugadores) {
        enviar_uint32(jugador.id);
        enviar_coordenada(jugador.x);
        enviar_coordenada(jugador.y);
        enviar_string(jugador.mapa);
        enviar_uint8(static_cast<std::uint8_t>(jugador.dir));
        enviar_bool(jugador.esta_moviendose);
        enviar_uint16(jugador.vida);
        enviar_uint16(jugador.energia);
        enviar_uint32(jugador.oro);
        enviar_uint16(jugador.vida_maxima);
        enviar_uint16(jugador.energia_maxima);
        enviar_bool(jugador.esta_inconsciente);
        enviar_bool(jugador.esta_grave);
        enviar_uint8(static_cast<std::uint8_t>(jugador.estilo_pelo));
        enviar_uint8(jugador.ropa.remera);
        enviar_uint8(jugador.ropa.pantalon);
    }
}
void ProtocoloServidor::enviar_enemigos(const std::vector<EnemigoDTO>& enemigos) {
    enviar_uint16(static_cast<std::uint16_t>(enemigos.size()));
    for (const EnemigoDTO& enemigo: enemigos) {
        enviar_uint32(enemigo.id);
        enviar_uint8(static_cast<std::uint8_t>(enemigo.tipo));
        enviar_coordenada(enemigo.x);
        enviar_coordenada(enemigo.y);
        enviar_uint8(static_cast<std::uint8_t>(enemigo.dir));
        enviar_bool(enemigo.esta_moviendose);
        enviar_bool(enemigo.esta_caido);
    }
}


void ProtocoloServidor::enviar_proyectiles(const std::vector<ProyectilDTO>& proyectiles) {
    enviar_uint16(static_cast<std::uint16_t>(proyectiles.size()));
    for (const ProyectilDTO& proyectil: proyectiles) {
        enviar_uint32(proyectil.id);
        enviar_uint8(static_cast<std::uint8_t>(proyectil.tipo));
        enviar_coordenada(proyectil.x);
        enviar_coordenada(proyectil.y);
    }
}
void ProtocoloServidor::enviar_animales(const std::vector<AnimalDTO>& animales) {
    enviar_uint16(static_cast<std::uint16_t>(animales.size()));
    for (const AnimalDTO& animal: animales) {
        enviar_uint32(animal.id);
        enviar_uint8(static_cast<std::uint8_t>(animal.tipo));
        enviar_coordenada(animal.x);
        enviar_coordenada(animal.y);
        enviar_uint8(static_cast<std::uint8_t>(animal.dir));
        enviar_bool(animal.esta_moviendose);
    }
}

void ProtocoloServidor::enviar(const JuegoSnapshot& snapshot) {
    enviar_opcode_sc(OpcodeSC::SNAPSHOT);
    enviar_uint32(snapshot.dia_actual);
    enviar_uint8(snapshot.hora_actual);
    enviar_uint8(snapshot.minuto_actual);
    enviar_jugadores(snapshot.jugadores);
    enviar_enemigos(snapshot.enemigos);
    enviar_proyectiles(snapshot.proyectiles);
    enviar_animales(snapshot.animales);
}


void ProtocoloServidor::enviar_inventario_datos(const InventarioDTO& inventario) {
    enviar_uint8(inventario.capacidad_maxima);
    enviar_uint16(static_cast<std::uint16_t>(inventario.casilleros.size()));
    for (const auto& casillero: inventario.casilleros) {
        enviar_uint8(static_cast<std::uint8_t>(casillero.objeto));
        enviar_uint8(static_cast<std::uint8_t>(casillero.calidad));
        enviar_uint8(casillero.cantidad);
    }
}

void ProtocoloServidor::enviar_mapa(const MapaDatosDTO& mapa) {
    enviar_string(mapa.nombre);
    enviar_uint16(mapa.ancho_tiles);
    enviar_uint16(mapa.alto_tiles);

    // Enviamos la capa de suelo
    enviar_uint32(static_cast<std::uint32_t>(mapa.suelo.size()));
    for (const std::uint32_t id_suelo: mapa.suelo) {
        enviar_uint32(id_suelo);
    }

    enviar_uint32(static_cast<std::uint32_t>(mapa.suelo_detalles.size()));
    for (const std::uint32_t id_decoracion: mapa.suelo_detalles) {
        enviar_uint32(id_decoracion);
    }
    // Enviamos la capa de decoracion
    enviar_uint32(static_cast<std::uint32_t>(mapa.decoracion.size()));
    for (const std::uint32_t id_decoracion: mapa.decoracion) {
        enviar_uint32(id_decoracion);
    }

    // Enviamos la capa de techos/copas
    enviar_uint32(static_cast<std::uint32_t>(mapa.techo.size()));
    for (const std::uint32_t id_techo: mapa.techo) {
        enviar_uint32(id_techo);
    }
}

void ProtocoloServidor::enviar(const JugadorCreadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::JUGADOR_CREADO);
    enviar_uint32(mensaje.id_jugador);
    enviar_mapa(mensaje.mapa);
    enviar_inventario_datos(mensaje.inventario);
}

void ProtocoloServidor::enviar(const MensajeChat& mensaje) {
    enviar_opcode_sc(OpcodeSC::MENSAJE_CHAT);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.tipo));
    enviar_string(mensaje.emisor);
    enviar_string(mensaje.texto);
}

void ProtocoloServidor::enviar(const RegaloRecibidoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::REGALO_RECIBIDO);
    enviar_uint32(mensaje.id_origen);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.objeto));
    enviar_uint8(static_cast<std::uint8_t>(mensaje.calidad));
    enviar_uint8(mensaje.cantidad);
}

void ProtocoloServidor::enviar(const ResultadoRegaloMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::RESULTADO_REGALO);
    enviar_bool(mensaje.aceptado);
    enviar_string(mensaje.nombre_destinatario);
}

void ProtocoloServidor::enviar(const InventarioActualizadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::INVENTARIO_ACTUALIZACION);
    enviar_inventario_datos(mensaje.inventario);
}

void ProtocoloServidor::enviar(const InfoJugadorMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::INFO_JUGADOR);
    enviar_uint32(mensaje.id_jugador);
    enviar_string(mensaje.nombre);
}

void ProtocoloServidor::enviar(const CambioMapaMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::CAMBIO_MAPA);
    enviar_mapa(mensaje.mapa);
    enviar_coordenada(mensaje.x);
    enviar_coordenada(mensaje.y);
}
void ProtocoloServidor::enviar(const CofreAbiertoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::INVENTARIO_COFRE);
    enviar_uint32(mensaje.cofre.id);
    enviar_inventario_datos(mensaje.cofre.inventario);
}

void ProtocoloServidor::enviar(const ObjetoAgregadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::OBJETO_AGREGADO);
    enviar_uint32(mensaje.id);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.tipo_objeto));
    enviar_coordenada(mensaje.x);
    enviar_coordenada(mensaje.y);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.estado));
    enviar_uint8(static_cast<std::uint8_t>(mensaje.orientacion));
}

void ProtocoloServidor::enviar(const ObjetoActualizadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::OBJETO_ACTUALIZADO);
    enviar_uint32(mensaje.id_objeto);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.estado));
}

void ProtocoloServidor::enviar(const ObjetoEliminadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::OBJETO_ELIMINADO);
    enviar_uint32(mensaje.id_objeto);
}

void ProtocoloServidor::enviar(const TerrenoActualizadoMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::TERRENO_ACTUALIZADO);
    enviar_uint32(mensaje.nuevo_id_suelo);
    enviar_uint16(mensaje.tile_x);
    enviar_uint16(mensaje.tile_y);
}

void ProtocoloServidor::enviar(const AccionRealizadaMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::ACCION_REALIZADA);
    enviar_uint32(mensaje.id);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.accion));
    enviar_uint8(static_cast<std::uint8_t>(mensaje.direccion));
}

void ProtocoloServidor::enviar(const NotificacionMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::NOTIFICACION);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.notif));
    enviar_uint32(mensaje.id_objeto);
}

void ProtocoloServidor::enviar(const FinDiaMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::FIN_DIA);
    enviar_string(mensaje.motivo);
}


void ProtocoloServidor::enviar(const CodigoMultiplayerMensaje& mensaje) {
    enviar_opcode_sc(OpcodeSC::CODIGO_MULTIPLAYER);
    enviar_uint32(mensaje.codigo);
}

void ProtocoloServidor::enviar(const JuegoCompletadoMensaje& /*mensaje*/) {
    enviar_opcode_sc(OpcodeSC::JUEGO_COMPLETADO);
}

void ProtocoloServidor::enviar(const OfrecerDormirMensaje& /*mensaje*/) {
    enviar_opcode_sc(OpcodeSC::OFRECER_DORMIR);
}
