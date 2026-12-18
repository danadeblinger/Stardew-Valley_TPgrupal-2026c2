#include "juego.h"

#include <cmath>
#include <utility>

#include "server/juego_modelo/interactuables/npc.h"

Juego::Juego(const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos,
             const ConfiguracionJuego& config, std::optional<DataPartida> data):
        gestor_mundos(gestor_mapas, config, registro_objetos,
                      data ? data->mapas : std::vector<DataMapa>{}),
        nombre_mundo(gestor_mapas.get_nombre_mundo()),
        registro_objetos(registro_objetos),
        config(config),
        partida_guardada(std::move(data)),
        gestor_regalos(registro_objetos),
        gestor_comercio(gestor_mundos, registro_objetos),
        gestor_centro(gestor_mundos, registro_objetos),
        gestor_tiempo(config.get_minutos_por_dia()),
        gestor_cheats(gestor_mundos, gestor_centro, gestor_tiempo) {
    if (partida_guardada.has_value()) {
        gestor_tiempo.establecer_dia(partida_guardada->dia_actual);
        // cargar_datos devuelve true si el set de dinero ya estaba completo al guardar
        if (gestor_centro.cargar_datos(partida_guardada->sets_comunitarios)) {
            gestor_comercio.activar_beneficio_dinero();
        }
    }
}


void Juego::notificar_ingreso_jugador(const Jugador& nuevo,
                                      ResultadoAccionCliente& resultado) const {
    const uint32_t id_nuevo = nuevo.get_id();

    // Le envia los datos de todos los jugadores al jugador recien llegado
    for (const auto& [id, otro]: jugadores) {
        resultado.a_jugador(id_nuevo, InfoJugadorMensaje{id, otro.get_nombre()});
    }

    // Les avisa a todos los demas jugadores que entró el nuevo jugador
    for (const auto& [id, otro]: jugadores) {
        if (id != id_nuevo) {
            resultado.a_jugador(id, InfoJugadorMensaje{id_nuevo, nuevo.get_nombre()});
        }
    }
}

Jugador& Juego::cargar_jugador(uint32_t id_jugador, const DataJugador& guardado) {
    const bool mapa_valido = gestor_mundos.get_mundo(guardado.mapa) != nullptr;
    const std::string nombre_mapa = mapa_valido ? guardado.mapa : std::string(NOMBRE_MAPA_INICIAL);
    const Posicion posicion = mapa_valido ? Posicion(guardado.x, guardado.y) :
                                            elegir_spawn(*gestor_mundos.get_mundo(nombre_mapa));

    auto insercion =
            jugadores.try_emplace(id_jugador, id_jugador, nombre_mapa, posicion, guardado.nombre,
                                  guardado.oro, config.get_jugador(), guardado.estilo_pelo);
    Jugador& jugador = insercion.first->second;
    if (gestor_centro.esta_completo(IdSet::PELEA)) {
        jugador.mejorar_vida_y_energia();
    }
    jugador.cargar_datos(guardado);
    return jugador;
}

Jugador& Juego::crear_jugador_nuevo(uint32_t id_jugador, const std::string& nombre_personaje,
                                    EstiloPelo estilo_pelo, const ColorRopa& ropa) {
    const MundoMapa* mundo = gestor_mundos.get_mundo(NOMBRE_MAPA_INICIAL);

    const uint32_t oro_inicial =
            static_cast<uint32_t>(rng.obtener_entre(ORO_INICIAL_MINIMO, ORO_INICIAL_MAXIMO));

    auto insercion =
            jugadores.try_emplace(id_jugador, id_jugador, mundo->get_nombre(), elegir_spawn(*mundo),
                                  nombre_personaje, oro_inicial, config.get_jugador(), estilo_pelo);
    Jugador& jugador = insercion.first->second;
    jugador.set_ropa(ropa);
    if (gestor_centro.esta_completo(IdSet::PELEA)) {
        jugador.mejorar_vida_y_energia();
    }
    return jugador;
}


std::optional<uint32_t> Juego::buscar_id_por_nombre(const std::string& nombre) const {
    for (const auto& [id, jugador]: jugadores) {
        if (jugador.get_nombre() == nombre) {
            return id;
        }
    }
    return std::nullopt;
}

void Juego::despertar_jugador(Jugador& jugador, ResultadoAccionCliente& resultado) {
    jugador.despertar();
    const MundoMapa* mundo = gestor_mundos.get_mundo(NOMBRE_MAPA_DESPERTAR);
    if (mundo == nullptr) {
        return;
    }
    const Posicion& spawn = jugador.get_posicion_cama();
    if (jugador.get_mapa() == NOMBRE_MAPA_DESPERTAR) {
        jugador.mover_a(spawn);
        return;
    }
    jugador.cambiar_mapa(NOMBRE_MAPA_DESPERTAR, spawn);
    mundo->presentar_a(jugador.get_id(), spawn, resultado);
}

void Juego::iniciar_nuevo_dia(ResultadoAccionCliente& resultado) {
    for (auto& [id, jugador]: jugadores) {
        despertar_jugador(jugador, resultado);
    }
    gestor_mundos.procesar_fin_de_dia();
    if (gestor_centro.al_empezar_nuevo_dia()) {
        gestor_comercio.activar_beneficio_dinero();
    }
    resultado.realizar_guardado_partida();
}


bool Juego::hay_jugador_cerca(const Posicion& punto, const std::string& nombre_mundo) const {
    const float radio = TAMANIO_TILE;
    for (const auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() != nombre_mundo) {
            continue;
        }
        const Posicion& p = jugador.get_hitbox().get_posicion();
        if (std::hypot(p.get_x() - punto.get_x(), p.get_y() - punto.get_y()) < radio) {
            return true;
        }
    }
    return false;
}

Posicion Juego::elegir_spawn(const MundoMapa& mundo) const {
    const Mapa& mapa = mundo.get_mapa();
    for (std::size_t i = 0; i < mapa.cantidad_de_apariciones(); ++i) {
        const Posicion candidata = mapa.get_aparicion(i);
        if (!hay_jugador_cerca(candidata, mundo.get_nombre())) {
            return candidata;
        }
    }
    return mapa.get_aparicion(0);
}

// Devuelve el id de otro jugador (del mismo mapa) que pisa el tile clickeado
std::optional<uint32_t> Juego::buscar_jugador_en_tile(const Jugador& emisor, uint16_t x_tile,
                                                      uint16_t y_tile) const {
    const Hitbox zona(Posicion(x_tile * TAMANIO_TILE, y_tile * TAMANIO_TILE), TAMANIO_TILE,
                      TAMANIO_TILE);
    for (const auto& [id, jugador]: jugadores) {
        if (id != emisor.get_id() && jugador.get_mapa() == emisor.get_mapa() &&
            jugador.get_hitbox().colisiona_con(zona)) {
            return id;
        }
    }
    return std::nullopt;
}
void Juego::guardar_jugadores_en_partida(DataPartida& data) const {
    for (const auto& [id, jugador]: jugadores) {
        DataJugador data_actual = jugador.obtener_data();
        const auto it = std::find_if(
                data.jugadores.begin(), data.jugadores.end(),
                [&](const DataJugador& guardado) { return guardado.nombre == data_actual.nombre; });
        if (it != data.jugadores.end()) {
            *it = data_actual;
        } else {
            data.jugadores.push_back(std::move(data_actual));
        }
    }
}

bool Juego::intentar_regalar_a_jugador(const Jugador& jugador, uint8_t casillero,
                                       TipoObjeto en_mano, uint16_t x_tile, uint16_t y_tile,
                                       ResultadoAccionCliente& resultado) {
    if (!gestor_regalos.es_regalable(en_mano)) {
        return false;
    }
    const std::optional<uint32_t> destinatario = buscar_jugador_en_tile(jugador, x_tile, y_tile);
    if (!destinatario) {
        return false;
    }
    gestor_regalos.ofrecer(jugador.get_id(), *destinatario, casillero, CANTIDAD_REGALO, jugadores,
                           resultado);
    return true;
}

void Juego::aplicar_objeto_de_inventario(Jugador& jugador, uint8_t casillero, TipoObjeto objeto,
                                         MundoMapa& mundo, uint16_t x_tile, uint16_t y_tile,
                                         ResultadoAccionCliente& resultado) {
    const Herramienta* herramienta = registro_objetos.get_herramienta(objeto);
    if (herramienta != nullptr) {
        jugador.usar_herramienta(*herramienta, x_tile, y_tile, mundo, resultado);
        return;
    }

    if (!registro_objetos.existe(objeto)) {
        return;
    }

    const InfoObjeto& info = registro_objetos[objeto];
    if (info.categoria == CategoriaObjeto::SEMILLA) {
        mundo.plantar_en(jugador, casillero, objeto, x_tile, y_tile, resultado);
    } else if (info.es_colocable) {
        mundo.colocar_decoracion(jugador, casillero, objeto, x_tile, y_tile, jugadores, resultado);
    }
}

std::vector<uint32_t> Juego::ids_en_mapa(const std::string& nombre_mapa) const {
    std::vector<uint32_t> ids;
    for (const auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() == nombre_mapa) {
            ids.push_back(id);
        }
    }
    return ids;
}

std::vector<std::string> Juego::nombres_mapas() const { return gestor_mundos.nombres_mapas(); }

Jugador* Juego::buscar_jugador(uint32_t id) {
    const auto it = jugadores.find(id);
    return it == jugadores.end() ? nullptr : &it->second;
}

//=====METODOS PUBLICOS======
ResultadoAccionCliente Juego::crear_jugador(uint32_t id_jugador,
                                            const std::string& nombre_personaje,
                                            EstiloPelo estilo_pelo, const ColorRopa& ropa) {
    const DataJugador* guardado = nullptr;
    if (partida_guardada.has_value()) {
        guardado = partida_guardada->buscar_jugador(nombre_personaje);
    }

    Jugador& jugador = (guardado != nullptr) ?
                               cargar_jugador(id_jugador, *guardado) :
                               crear_jugador_nuevo(id_jugador, nombre_personaje, estilo_pelo, ropa);

    const MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());

    ResultadoAccionCliente resultado;
    jugador.establecer_posicion_cama(
            gestor_mundos.asignar_cama_a_jugador(jugador.get_nombre(), resultado));
    resultado.a_jugador(id_jugador, JugadorCreadoMensaje{id_jugador, mundo->get_mapa().get_dto(),
                                                         jugador.get_inventario_dto()});

    notificar_ingreso_jugador(jugador, resultado);

    for (const ObjetoAgregadoMensaje& objeto: mundo->get_objetos_agregados()) {
        resultado.a_jugador(id_jugador, objeto);
    }

    if (gestor_tiempo.esta_detenido()) {
        resultado.a_jugador(id_jugador, FinDiaMensaje{MSG_FIN_DIA_TIEMPO});
    }
    return resultado;
}

ResultadoAccionCliente Juego::remover_jugador(uint32_t id) {
    ResultadoAccionCliente resultado;
    gestor_regalos.al_desconectar_jugador(id);
    jugadores.erase(id);
    if (gestor_tiempo.al_desconectar_jugador(id, jugadores)) {
        iniciar_nuevo_dia(resultado);
    }
    return resultado;
}

void Juego::iniciar_movimiento_jugador(uint32_t id_jugador, Direccion direccion) {
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador != nullptr && !jugador->esta_durmiendo()) {
        jugador->iniciar_movimiento(direccion);
    }
}

void Juego::detener_movimiento_jugador(uint32_t id) {
    Jugador* jugador = buscar_jugador(id);
    if (jugador != nullptr) {
        jugador->detener_movimiento();
    }
}

ResultadoAccionCliente Juego::iniciar_defensa_jugador(uint32_t id_jugador, uint8_t casillero) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador == nullptr) {
        return resultado;
    }
    if (jugador->esta_inconsciente()) {
        return resultado;
    }
    const std::optional<Casillero> objeto = jugador->get_objeto_usado(casillero);
    if (!objeto || objeto->objeto != TipoObjeto::ESPADA) {
        return resultado;
    }
    jugador->iniciar_defensa();
    return resultado;
}

ResultadoAccionCliente Juego::detener_defensa_jugador(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador == nullptr) {
        return resultado;
    }
    jugador->detener_defensa();
    return resultado;
}

ResultadoAccionCliente Juego::chat_publico(uint32_t id_emisor, const std::string& texto) {
    ResultadoAccionCliente resultado;

    const Jugador* emisor = buscar_jugador(id_emisor);
    if (emisor == nullptr) {
        return resultado;
    }
    resultado.a_todos(MensajeChat{TipoChat::PUBLICO, emisor->get_nombre(), texto});
    return resultado;
}

ResultadoAccionCliente Juego::chat_privado(uint32_t id_emisor, const std::string& destinatario,
                                           const std::string& texto) {
    ResultadoAccionCliente resultado;

    const Jugador* emisor = buscar_jugador(id_emisor);
    if (emisor == nullptr) {
        return resultado;
    }
    const std::optional<uint32_t> id_destino = buscar_id_por_nombre(destinatario);
    if (!id_destino) {
        resultado.envio_error_a(id_emisor, MSG_JUGADOR_NO_ENCONTRADO + destinatario);
        return resultado;
    }

    const MensajeChat privado{TipoChat::PRIVADO, emisor->get_nombre(),
                              std::string(1, PREFIJO_CHAT_PRIVADO) + destinatario + " " + texto};
    resultado.a_jugador(id_emisor, privado);

    if (*id_destino != id_emisor) {
        resultado.a_jugador(*id_destino, privado);
    }

    return resultado;
}

ResultadoAccionCliente Juego::ofrecer_regalo(uint32_t id_emisor, uint32_t id_destinatario,
                                             uint8_t casillero, uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    gestor_regalos.ofrecer(id_emisor, id_destinatario, casillero, cantidad, jugadores, resultado);
    return resultado;
}

ResultadoAccionCliente Juego::responder_regalo(uint32_t id_destinatario, uint32_t id_emisor,
                                               bool es_aceptado) {
    ResultadoAccionCliente resultado;
    gestor_regalos.responder(id_destinatario, id_emisor, es_aceptado, jugadores, resultado);
    return resultado;
}

ResultadoAccionCliente Juego::interactuar(uint32_t id_jugador, uint16_t x_tile, uint16_t y_tile) {
    ResultadoAccionCliente resultado;

    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador == nullptr) {
        return resultado;
    }

    MundoMapa* mundo = gestor_mundos.get_mundo(jugador->get_mapa());
    if (mundo == nullptr) {
        return resultado;
    }

    mundo->interactuar_con(*jugador, x_tile, y_tile, resultado);
    return resultado;
}


ResultadoAccionCliente Juego::usar_objeto(uint32_t id_jugador, uint8_t casillero, uint16_t x_tile,
                                          uint16_t y_tile) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador == nullptr) {
        return resultado;
    }

    MundoMapa* mundo = gestor_mundos.get_mundo(jugador->get_mapa());
    if (!mundo || jugador->esta_inconsciente() || jugador->esta_durmiendo()) {
        return resultado;
    }

    const std::optional<Casillero> slot = jugador->get_objeto_usado(casillero);
    const TipoObjeto en_mano = slot ? slot->objeto : TipoObjeto::NINGUNO;

    // Si tengo algo regalable en la mano y clickeo a otro jugador, es un regalo
    if (intentar_regalar_a_jugador(*jugador, casillero, en_mano, x_tile, y_tile, resultado)) {
        return resultado;
    }

    // Si hay un objeto en el tile y lo que tengo en la mano no es lo que lo afecta:
    if (mundo->es_interaccion(x_tile, y_tile, en_mano)) {
        mundo->interactuar_con(*jugador, x_tile, y_tile, resultado);
        return resultado;
    }
    // si tengo la mano vacía y nada con qué interactuar no pasa nada
    if (!slot) {
        return resultado;
    }

    aplicar_objeto_de_inventario(*jugador, casillero, slot->objeto, *mundo, x_tile, y_tile,
                                 resultado);
    return resultado;
}


ResultadoAccionCliente Juego::depositar_en_cofre(uint32_t id_jugador, uint32_t id_cofre,
                                                 uint8_t casillero, uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    MundoMapa* mundo = jugador ? gestor_mundos.get_mundo(jugador->get_mapa()) : nullptr;
    if (mundo != nullptr) {
        mundo->get_cofres().depositar(id_cofre, *jugador, casillero, cantidad, resultado);
    }
    return resultado;
}

ResultadoAccionCliente Juego::retirar_de_cofre(uint32_t id_jugador, uint32_t id_cofre,
                                               uint8_t casillero, uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    MundoMapa* mundo = jugador ? gestor_mundos.get_mundo(jugador->get_mapa()) : nullptr;
    if (mundo != nullptr) {
        mundo->get_cofres().retirar_a(id_cofre, *jugador, casillero, cantidad, resultado);
    }
    return resultado;
}

JuegoSnapshot Juego::get_snapshot(const std::string& nombre_mapa) const {
    JuegoSnapshot snapshot;
    snapshot.dia_actual = gestor_tiempo.get_dia();
    snapshot.hora_actual = gestor_tiempo.get_hora();
    snapshot.minuto_actual = gestor_tiempo.get_minuto();

    for (const auto& [id, jugador]: jugadores) {
        snapshot.jugadores.push_back(jugador.get_jugador_dto());
    }

    const MundoMapa* mundo = gestor_mundos.get_mundo(nombre_mapa);
    if (mundo != nullptr) {
        snapshot.enemigos = mundo->get_enemigos_dto();
        snapshot.proyectiles = mundo->get_proyectiles_dto();
        snapshot.animales = mundo->get_animales_dto();
    }
    return snapshot;
}


ResultadoAccionCliente Juego::actualizar(float delta_time) {
    ResultadoAccionCliente resultado;
    const bool dia_estaba_activo = !gestor_tiempo.esta_detenido();

    if (gestor_tiempo.actualizar(delta_time)) {
        gestor_mundos.actualizar(delta_time, jugadores, resultado);
        gestor_centro.procesar_avances_pelea(jugadores, resultado);
    }

    if (dia_estaba_activo) {
        gestor_tiempo.verificar_fin_dia(jugadores, resultado);
    }

    return resultado;
}
ResultadoAccionCliente Juego::confirmar_fin_dia(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    if (gestor_tiempo.confirmar_fin_dia(id_jugador, jugadores)) {
        iniciar_nuevo_dia(resultado);
    }
    return resultado;
}

ResultadoAccionCliente Juego::dormir(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador != nullptr) {
        const MundoMapa* mundo = gestor_mundos.get_mundo(jugador->get_mapa());
        const bool en_cabana = mundo != nullptr && mundo->get_mapa().es_interior_cabana();
        gestor_tiempo.dormir(*jugador, en_cabana, resultado);
    }
    return resultado;
}


ResultadoAccionCliente Juego::consultar_catalogo(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador != nullptr) {
        gestor_comercio.consultar_catalogo(*jugador, resultado);
    }
    return resultado;
}

ResultadoAccionCliente Juego::comprar_a_npc(uint32_t id_jugador, const std::string& item,
                                            uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador != nullptr) {
        gestor_comercio.comprar_a_npc(*jugador, item, cantidad, resultado);
    }
    return resultado;
}

ResultadoAccionCliente Juego::vender_a_npc(uint32_t id_jugador, const std::string& item,
                                           uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador != nullptr) {
        gestor_comercio.vender_a_npc(*jugador, item, cantidad, resultado);
    }
    return resultado;
}


ResultadoAccionCliente Juego::aplicar_cheat(uint32_t id_jugador, const CheatMensaje& cheat) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador != nullptr && gestor_cheats.aplicar(*jugador, cheat, jugadores, resultado)) {
        iniciar_nuevo_dia(resultado);
    }
    return resultado;
}

ResultadoAccionCliente Juego::consultar_set(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador != nullptr) {
        gestor_centro.consultar_set(*jugador, resultado);
    }
    return resultado;
}

ResultadoAccionCliente Juego::agregar_a_set(uint32_t id_jugador, const std::string& item,
                                            uint16_t cantidad) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador != nullptr) {
        gestor_centro.agregar_a_set(*jugador, item, cantidad, jugadores, resultado);
    }
    return resultado;
}

DataPartida Juego::obtener_datos() {
    DataPartida data;
    if (partida_guardada.has_value()) {
        data = *partida_guardada;
    }
    data.mundo = nombre_mundo;
    data.dia_actual = gestor_tiempo.get_dia();
    data.mapas = gestor_mundos.obtener_datos_mapas();
    data.sets_comunitarios = gestor_centro.obtener_datos();
    guardar_jugadores_en_partida(data);
    partida_guardada = data;
    return data;
}
