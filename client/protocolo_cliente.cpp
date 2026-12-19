#include "protocolo_cliente.h"

#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

ProtocoloCliente::ProtocoloCliente(Socket&& socket): Protocolo(std::move(socket)) {}

void ProtocoloCliente::enviar_accion(const AccionCliente& accion) {
    std::visit([this](const auto& mensaje) { enviar(mensaje); }, accion);
}

void ProtocoloCliente::enviar(const InteractuarMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::INTERACTUAR);
    enviar_uint16(mensaje.x_tile);
    enviar_uint16(mensaje.y_tile);
}

void ProtocoloCliente::enviar(const UsarObjetoMensaje& mensaje) {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeCS::USAR_OBJETO));
    enviar_uint8(mensaje.casillero);
    enviar_uint16(mensaje.x_tile);
    enviar_uint16(mensaje.y_tile);
}

void ProtocoloCliente::enviar(const IniciarMovimientoMensaje& mensaje) {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeCS::INICIAR_MOVIMIENTO));
    enviar_uint8(static_cast<std::uint8_t>(mensaje.direccion));
}

void ProtocoloCliente::enviar(const DetenerMovimientoMensaje& /*mensaje*/) {
    enviar_uint8(static_cast<std::uint8_t>(OpcodeCS::DETENER_MOVIMIENTO));
}

void ProtocoloCliente::enviar(const ChatPublicoMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::CHAT_PUBLICO);
    enviar_string(mensaje.texto);
}

void ProtocoloCliente::enviar(const ChatPrivadoMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::CHAT_PRIVADO);
    enviar_string(mensaje.destinatario);
    enviar_string(mensaje.texto);
}

void ProtocoloCliente::enviar(const ComprarMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::COMPRAR);
    enviar_string(mensaje.item);
    enviar_uint8(mensaje.cantidad);
}

void ProtocoloCliente::enviar(const VenderMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::VENDER);
    enviar_string(mensaje.item);
    enviar_uint8(mensaje.cantidad);
}

void ProtocoloCliente::enviar(const OfrecerRegaloMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::OFRECER_REGALO);
    enviar_uint32(mensaje.id_objetivo);
    enviar_uint8(mensaje.casillero);
    enviar_uint8(mensaje.cantidad);
}

void ProtocoloCliente::enviar(const ResponderRegaloMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::RESPONDER_REGALO);
    enviar_uint32(mensaje.id_objetivo);
    enviar_bool(mensaje.es_aceptado);
}

void ProtocoloCliente::enviar(const CheatMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::CHEAT);
    enviar_uint8(static_cast<std::uint8_t>(mensaje.accion));
    enviar_uint8(static_cast<std::uint8_t>(mensaje.objetivo));
    enviar_uint32(mensaje.cantidad);
}

void ProtocoloCliente::enviar(const AgregarASetMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::AGREGAR_AL_SET);
    enviar_string(mensaje.item);
    enviar_uint16(mensaje.cantidad);
}

void ProtocoloCliente::enviar(const GenerarCodigoMultiplayerMensaje& /*mensaje*/) {
    enviar_opcode_cs(OpcodeCS::PEDIR_CODIGO_MULTIPLAYER);
}

void ProtocoloCliente::enviar(const DepositarEnCofreMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::DEPOSITAR_EN_COFRE);
    enviar_uint32(mensaje.id_cofre);
    enviar_uint8(mensaje.casillero);
    enviar_uint8(mensaje.cantidad);
}

void ProtocoloCliente::enviar(const RetirarDeCofreMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::RETIRAR_DE_COFRE);
    enviar_uint32(mensaje.id_cofre);
    enviar_uint8(mensaje.casillero);
    enviar_uint8(mensaje.cantidad);
}

void ProtocoloCliente::enviar(const IniciarDefensaMensaje& mensaje) {
    enviar_opcode_cs(OpcodeCS::INICIAR_DEFENSA);
    enviar_uint8(mensaje.casillero);
}

void ProtocoloCliente::enviar(const DetenerDefensaMensaje& /*mensaje*/) {
    enviar_opcode_cs(OpcodeCS::DETENER_DEFENSA);
}

void ProtocoloCliente::enviar(const ConfirmarFinDiaMensaje& /*mensaje*/) {
    enviar_opcode_cs(OpcodeCS::CONFIRMAR_FIN_DIA);
}

void ProtocoloCliente::enviar(const ConsultarCatalogoMensaje& /*mensaje*/) {
    enviar_opcode_cs(OpcodeCS::CONSULTAR_CATALOGO);
}

void ProtocoloCliente::enviar(const ConsultarSetMensaje& /*mensaje*/) {
    enviar_opcode_cs(OpcodeCS::CONSULTAR_SET);
}

void ProtocoloCliente::enviar(const DormirMensaje& /*mensaje*/) {
    enviar_opcode_cs(OpcodeCS::DORMIR);
}


std::vector<InfoPartida> ProtocoloCliente::recibir_lista_partidas() {
    std::vector<InfoPartida> partidas;
    const std::uint16_t cantidad = recibir_uint16();

    for (std::uint16_t i = 0; i < cantidad; i++) {
        InfoPartida partida;
        partida.id = recibir_uint32();
        partida.nombre = recibir_string();
        partida.duenio = recibir_string();
        partida.jugadores_actuales = recibir_uint8();
        partida.max_jugadores = recibir_uint8();
        partida.es_multiplayer = recibir_bool();
        const std::uint8_t pelo = recibir_uint8();
        partida.estilo_pelo =
                (pelo < CANTIDAD_ESTILOS_PELO) ? static_cast<EstiloPelo>(pelo) : EstiloPelo::LONG;
        partida.ropa.remera = ColorRopa::validar(recibir_uint8());
        partida.ropa.pantalon = ColorRopa::validar(recibir_uint8());
        partidas.push_back(std::move(partida));
    }
    return partidas;
}


std::vector<std::string> ProtocoloCliente::recibir_lista_mundos() {
    std::vector<std::string> mundos;
    const std::uint16_t cantidad = recibir_uint16();
    for (std::uint16_t i = 0; i < cantidad; i++) {
        mundos.push_back(recibir_string());
    }
    return mundos;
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
        case OpcodeCS::UNIRSE:
        case OpcodeCS::RETOMAR_PARTIDA:
            if (respuesta.exito) {
                respuesta.id_jugador = recibir_uint32();
            }
            break;

        case OpcodeCS::LISTAR:
            respuesta.partidas = recibir_lista_partidas();
            break;

        case OpcodeCS::LISTAR_MUNDOS:
            respuesta.mundos = recibir_lista_mundos();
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
            enviar_uint8(static_cast<std::uint8_t>(pedido.estilo_pelo));
            enviar_uint8(pedido.ropa.remera);
            enviar_uint8(pedido.ropa.pantalon);
            enviar_uint8(pedido.max_jugadores);
            enviar_string(pedido.nombre_mundo);
            break;

        case OpcodeCS::UNIRSE:
            enviar_uint32(pedido.codigo);
            enviar_string(pedido.nombre_personaje);
            enviar_uint8(static_cast<std::uint8_t>(pedido.estilo_pelo));
            enviar_uint8(pedido.ropa.remera);
            enviar_uint8(pedido.ropa.pantalon);
            break;

        case OpcodeCS::LISTAR:
            enviar_string(pedido.nombre_personaje);
            break;
        case OpcodeCS::RETOMAR_PARTIDA:
            enviar_uint32(pedido.id);
            enviar_string(pedido.nombre_personaje);
            break;

        case OpcodeCS::LISTAR_MUNDOS:
            break;  // solo el opcode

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
        jugador.x = recibir_coordenada();
        jugador.y = recibir_coordenada();
        jugador.mapa = recibir_string();
        jugador.dir = static_cast<Direccion>(recibir_uint8());
        jugador.esta_moviendose = recibir_bool();
        jugador.vida = recibir_uint16();
        jugador.energia = recibir_uint16();
        jugador.oro = recibir_uint32();
        jugador.vida_maxima = recibir_uint16();
        jugador.energia_maxima = recibir_uint16();
        jugador.esta_inconsciente = recibir_bool();
        jugador.esta_grave = recibir_bool();
        jugador.estilo_pelo = static_cast<EstiloPelo>(recibir_uint8());
        jugador.ropa.remera = recibir_uint8();
        jugador.ropa.pantalon = recibir_uint8();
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
        enemigo.x = recibir_coordenada();
        enemigo.y = recibir_coordenada();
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
        case OpcodeSC::CAMBIO_MAPA:
            return recibir_cambio_mapa();
        case OpcodeSC::INVENTARIO_ACTUALIZACION:
            return InventarioActualizadoMensaje{recibir_inventario()};
        case OpcodeSC::MENSAJE_CHAT:
            return recibir_mensaje_chat();
        case OpcodeSC::ACCION_REALIZADA:
            return recibir_accion_realizada();
        case OpcodeSC::OBJETO_AGREGADO:
            return recibir_objeto_agregado();
        case OpcodeSC::OBJETO_ACTUALIZADO:
            return recibir_objeto_actualizado();
        case OpcodeSC::OBJETO_ELIMINADO:
            return ObjetoEliminadoMensaje{recibir_uint32()};
        case OpcodeSC::TERRENO_ACTUALIZADO:
            return recibir_terreno_actualizado();
        case OpcodeSC::NOTIFICACION:
            return recibir_notificacion();
        case OpcodeSC::INVENTARIO_COFRE:
            return recibir_cofre_abierto();
        case OpcodeSC::REGALO_RECIBIDO:
            return recibir_regalo_recibido();
        case OpcodeSC::RESULTADO_REGALO:
            return recibir_resultado_regalo();
        case OpcodeSC::FIN_DIA:
            return recibir_fin_dia_mensaje();
        case OpcodeSC::CODIGO_MULTIPLAYER:
            return recibir_codigo_multiplayer();
        case OpcodeSC::JUEGO_COMPLETADO:
            return JuegoCompletadoMensaje{};
        case OpcodeSC::OFRECER_DORMIR:
            return OfrecerDormirMensaje{};
        default:
            throw std::runtime_error("Opcode de servidor desconocido");
    }
}

JuegoSnapshot ProtocoloCliente::recibir_snapshot() {
    JuegoSnapshot snapshot;
    snapshot.dia_actual = recibir_uint32();
    snapshot.hora_actual = recibir_uint8();
    snapshot.minuto_actual = recibir_uint8();
    snapshot.jugadores = recibir_jugadores();
    snapshot.enemigos = recibir_enemigos();
    snapshot.proyectiles = recibir_proyectiles();
    snapshot.animales = recibir_animales();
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

    uint32_t tam_suelo = recibir_uint32();
    mapa.suelo.reserve(tam_suelo);
    for (uint32_t i = 0; i < tam_suelo; ++i) {
        mapa.suelo.push_back(recibir_uint32());
    }

    uint32_t tam_suelo_d = recibir_uint32();
    mapa.suelo_detalles.reserve(tam_suelo_d);
    for (uint32_t i = 0; i < tam_suelo_d; ++i) {
        mapa.suelo_detalles.push_back(recibir_uint32());
    }

    uint32_t tam_decoracion = recibir_uint32();
    mapa.decoracion.reserve(tam_decoracion);
    for (uint32_t i = 0; i < tam_decoracion; ++i) {
        mapa.decoracion.push_back(recibir_uint32());
    }
    uint32_t tam_techo = recibir_uint32();

    mapa.techo.reserve(tam_techo);
    for (uint32_t i = 0; i < tam_techo; ++i) {
        mapa.techo.push_back(recibir_uint32());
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
        proyectil.x = recibir_coordenada();
        proyectil.y = recibir_coordenada();
        proyectiles.push_back(proyectil);
    }
    return proyectiles;
}

std::vector<AnimalDTO> ProtocoloCliente::recibir_animales() {
    std::vector<AnimalDTO> animales;
    const std::uint16_t cantidad = recibir_uint16();
    for (std::uint16_t i = 0; i < cantidad; i++) {
        AnimalDTO animal;
        animal.id = recibir_uint32();
        animal.tipo = static_cast<TipoObjeto>(recibir_uint8());
        animal.x = recibir_coordenada();
        animal.y = recibir_coordenada();
        animal.dir = static_cast<Direccion>(recibir_uint8());
        animal.esta_moviendose = recibir_bool();
        animales.push_back(animal);
    }
    return animales;
}

InfoJugadorMensaje ProtocoloCliente::recibir_info_jugador() {
    InfoJugadorMensaje mensaje;
    mensaje.id_jugador = recibir_uint32();
    mensaje.nombre = recibir_string();
    return mensaje;
}

AccionRealizadaMensaje ProtocoloCliente::recibir_accion_realizada() {
    AccionRealizadaMensaje mensaje;
    mensaje.id = recibir_uint32();
    mensaje.accion = static_cast<AccionAnimada>(recibir_uint8());
    mensaje.direccion = static_cast<Direccion>(recibir_uint8());
    return mensaje;
}

ObjetoAgregadoMensaje ProtocoloCliente::recibir_objeto_agregado() {
    ObjetoAgregadoMensaje mensaje;
    mensaje.id = recibir_uint32();
    mensaje.tipo_objeto = static_cast<TipoObjeto>(recibir_uint8());
    mensaje.x = recibir_coordenada();
    mensaje.y = recibir_coordenada();
    mensaje.estado = static_cast<EstadoObjeto>(recibir_uint8());
    mensaje.orientacion = static_cast<Direccion>(recibir_uint8());
    return mensaje;
}

ObjetoActualizadoMensaje ProtocoloCliente::recibir_objeto_actualizado() {
    ObjetoActualizadoMensaje mensaje;
    mensaje.id_objeto = recibir_uint32();
    mensaje.estado = static_cast<EstadoObjeto>(recibir_uint8());
    return mensaje;
}

TerrenoActualizadoMensaje ProtocoloCliente::recibir_terreno_actualizado() {
    TerrenoActualizadoMensaje mensaje;
    mensaje.nuevo_id_suelo = recibir_uint32();
    mensaje.tile_x = recibir_uint16();
    mensaje.tile_y = recibir_uint16();
    return mensaje;
}

NotificacionMensaje ProtocoloCliente::recibir_notificacion() {
    NotificacionMensaje mensaje;
    mensaje.notif = static_cast<TipoNotificacion>(recibir_uint8());
    mensaje.id_objeto = recibir_uint32();
    return mensaje;
}

MensajeChat ProtocoloCliente::recibir_mensaje_chat() {
    MensajeChat mensaje;
    mensaje.tipo = static_cast<TipoChat>(recibir_uint8());
    mensaje.emisor = recibir_string();
    mensaje.texto = recibir_string();
    return mensaje;
}

CofreAbiertoMensaje ProtocoloCliente::recibir_cofre_abierto() {
    CofreAbiertoMensaje mensaje;
    mensaje.cofre.id = recibir_uint32();
    mensaje.cofre.inventario = recibir_inventario();
    return mensaje;
}

RegaloRecibidoMensaje ProtocoloCliente::recibir_regalo_recibido() {
    RegaloRecibidoMensaje mensaje;
    mensaje.id_origen = recibir_uint32();
    mensaje.objeto = static_cast<TipoObjeto>(recibir_uint8());
    mensaje.calidad = static_cast<Calidad>(recibir_uint8());
    mensaje.cantidad = recibir_uint8();
    return mensaje;
}

ResultadoRegaloMensaje ProtocoloCliente::recibir_resultado_regalo() {
    ResultadoRegaloMensaje mensaje;
    mensaje.aceptado = recibir_bool();
    mensaje.nombre_destinatario = recibir_string();
    return mensaje;
}

FinDiaMensaje ProtocoloCliente::recibir_fin_dia_mensaje() {
    FinDiaMensaje mensaje;
    mensaje.motivo = recibir_string();
    return mensaje;
}


CambioMapaMensaje ProtocoloCliente::recibir_cambio_mapa() {
    CambioMapaMensaje mensaje;
    mensaje.mapa = recibir_mapa();
    mensaje.x = recibir_coordenada();
    mensaje.y = recibir_coordenada();
    return mensaje;
}


CodigoMultiplayerMensaje ProtocoloCliente::recibir_codigo_multiplayer() {
    CodigoMultiplayerMensaje mensaje;
    mensaje.codigo = recibir_uint32();
    return mensaje;
}
