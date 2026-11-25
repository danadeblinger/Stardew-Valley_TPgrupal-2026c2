#include "juego.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "server/juego_modelo/interactuables/cofre.h"
#include "server/juego_modelo/interactuables/npc.h"


Juego::Juego(const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos, const ConfiguracionJuego& config, std::optional<DataPartida> data):
    gestor_mundos(gestor_mapas, config, registro_objetos, data ? data->mapas : std::vector<DataMapa>{}), registro_objetos(registro_objetos), config(config),
        reloj(config.get_minutos_por_dia()), partida_guardada(std::move(data)), centro_comunitario(registro_objetos) {

    if (partida_guardada.has_value()) {
        reloj.establecer_dia(partida_guardada->dia_actual);
        centro_comunitario.cargar_datos(partida_guardada->sets_comunitarios);
        if (centro_comunitario.esta_completo(IdSet::DINERO)) {
            mercado = Mercado{PORCENTAJE_DESCUENTO_MERCADO, PORCENTAJE_VENTA_DOBLE};
        }
    }
}

Jugador& Juego::cargar_jugador(uint32_t id_jugador, const DataJugador& guardado) {
    const bool mapa_valido = gestor_mundos.get_mundo(guardado.mapa) != nullptr;
    const std::string nombre_mapa = mapa_valido ? guardado.mapa : std::string(NOMBRE_MAPA_INICIAL);
    const Posicion posicion = mapa_valido ? Posicion(guardado.x, guardado.y) : elegir_spawn(*gestor_mundos.get_mundo(nombre_mapa));

    auto insercion = jugadores.try_emplace(id_jugador, id_jugador, nombre_mapa, posicion,  guardado.nombre, guardado.oro, config.get_jugador());
    Jugador& jugador = insercion.first->second;
    jugador.cargar_datos(guardado);
    return jugador;
}

Jugador& Juego::crear_jugador_nuevo(uint32_t id_jugador, const std::string& nombre_personaje) {
    const MundoMapa* mundo = gestor_mundos.get_mundo(NOMBRE_MAPA_INICIAL);

    const uint32_t oro_inicial = static_cast<uint32_t>( rng.obtener_entre(ORO_INICIAL_MINIMO, ORO_INICIAL_MAXIMO));

    auto insercion = jugadores.try_emplace(id_jugador, id_jugador, mundo->get_nombre(), elegir_spawn(*mundo), nombre_personaje, oro_inicial, config.get_jugador());
    return insercion.first->second;
}

std::optional<uint32_t> Juego::buscar_id_por_nombre(const std::string& nombre) const {
    for (const auto& [id, jugador]: jugadores) {
        if (jugador.get_nombre() == nombre) {
            return id;
        }
    }
    return std::nullopt;
}

void Juego::manejo_desconexion_jugador_regalo(std::uint32_t id_jugador) {
    // El jugador que se desconecta era el destinatario (tenia un regalo esperando respuesta)
    auto it_destinatario = regalos_pendientes.find(id_jugador);
    if (it_destinatario != regalos_pendientes.end()) {
        RegaloPendiente regalo = it_destinatario->second;

        // Se devuelve el item que se queria regalar al emisor si este todavia esta conectado
        auto it_emisor = jugadores.find(regalo.id_emisor);
        if (it_emisor != jugadores.end()) {
            auto& emisor = it_emisor->second;
            emisor.guardar_objeto(regalo.objeto, regalo.calidad, regalo.cantidad);
        }
        regalos_pendientes.erase(it_destinatario);
    }

    // El jugador que se desconecta era el emisor (ofreció un regalo y el destinatario no respondió)
    for (auto it = regalos_pendientes.begin(); it != regalos_pendientes.end();) {
        if (it->second.id_emisor == id_jugador) {
            it = regalos_pendientes.erase(it);
            // Como la partida solo se guarda al terminar el día y no al desconectarse,
            // se descarta el regalo pendiente y el emisor queda en el estado del ultimo guardado, conservando el objeto que queria regalar
        } else {
            ++it;
        }
    }
}

bool Juego::todos_terminaron_el_dia() const {
    if (jugadores.empty()) {
        return false;
    }
    return std::all_of(jugadores.begin(), jugadores.end(), [](const auto& entrada) {
        return entrada.second.esta_inconsciente() || entrada.second.esta_durmiendo();
    });
}

bool Juego::todos_confirmaron() const {
    return !jugadores.empty() && confirmaron_fin_dia.size() == jugadores.size();
}

ResultadoAccionCliente Juego::crear_jugador(uint32_t id_jugador, const std::string& nombre_personaje) {
    const DataJugador* guardado = nullptr;
    if (partida_guardada.has_value()) {
        guardado = partida_guardada->buscar_jugador(nombre_personaje);
    }

    Jugador& jugador = (guardado != nullptr) ? cargar_jugador(id_jugador, *guardado) : crear_jugador_nuevo(id_jugador, nombre_personaje);
    
    const MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());

    ResultadoAccionCliente resultado;
    jugador.establecer_posicion_cama(gestor_mundos.asignar_cama_a_jugador(jugador.get_nombre(), resultado));
    resultado.a_jugador(id_jugador, JugadorCreadoMensaje{id_jugador, mundo->get_mapa().get_dto(),  jugador.get_inventario_dto()});

    //Le envia los datos de todos los jugadores al jugador recien llegado
    for (const auto& [id, otro]: jugadores) {
        resultado.a_jugador(id_jugador, InfoJugadorMensaje{id, otro.get_nombre()});
    }

    // Les avisa a todos los demas jugadores que entró el nuevo jugador
    for (const auto& [id, otro]: jugadores) {
        if (id != id_jugador) {
            resultado.a_jugador(id, InfoJugadorMensaje{id_jugador, jugador.get_nombre()});
        }
    }

    for (const ObjetoAgregadoMensaje& objeto: mundo->get_objetos_agregados()) {
        resultado.a_jugador(id_jugador, objeto);
    }

    if (reloj.esta_detenido()) {
        resultado.a_jugador(
            id_jugador,
            FinDiaMensaje{"El día terminó. Presiona Enter para empezar un nuevo día."});
    }
    return resultado;
}

ResultadoAccionCliente Juego::remover_jugador(uint32_t id) {
    ResultadoAccionCliente resultado;
    manejo_desconexion_jugador_regalo(id);
    jugadores.erase(id);
    confirmaron_fin_dia.erase(id);
    // Si el dia estaba terminado y ya no queda nadie sin confirmar, el dia sigue
    // Y si se fue el ultimo, arranca un dia nuevo para no dejar el mundo congelado
    if (reloj.esta_detenido() && (jugadores.empty() || todos_confirmaron())) {
        empezar_nuevo_dia(resultado);
    }
    return resultado;
}

void Juego::iniciar_movimiento_jugador(uint32_t id_jugador, Direccion direccion) {
    auto jugador = jugadores.find(id_jugador);

    if (jugador != jugadores.end() && !jugador->second.esta_durmiendo()) {
       jugador->second.iniciar_movimiento(direccion);
    }
}

void Juego::detener_movimiento_jugador(uint32_t id) {
    auto jugador = jugadores.find(id);

    if (jugador != jugadores.end()) {
        jugador->second.detener_movimiento();
    }
}

ResultadoAccionCliente Juego::iniciar_defensa_jugador(uint32_t id_jugador, uint8_t casillero) {
    ResultadoAccionCliente resultado;
    auto it = jugadores.find(id_jugador);
    if (it == jugadores.end()) {
        return resultado;
    }
    Jugador& jugador = it->second;
    if (jugador.esta_inconsciente()) {
        return resultado;
    }
    const std::optional<Casillero> objeto = jugador.get_objeto_usado(casillero);
    if (!objeto || objeto->objeto != TipoObjeto::ESPADA) {
        return resultado; 
    }
    jugador.iniciar_defensa();
    return resultado;
}

ResultadoAccionCliente Juego::detener_defensa_jugador(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    auto it = jugadores.find(id_jugador);
    if (it == jugadores.end()) {
        return resultado;
    }
    it->second.detener_defensa();
    return resultado;
}

ResultadoAccionCliente Juego::chat_publico(uint32_t id_emisor, const std::string& texto) {
    ResultadoAccionCliente resultado;

    const auto emisor = jugadores.find(id_emisor);
    if (emisor == jugadores.end()) {
        return resultado;
    }

    resultado.a_todos(MensajeChat{TipoChat::PUBLICO, emisor->second.get_nombre(), texto});
    return resultado;
}

ResultadoAccionCliente Juego::chat_privado(uint32_t id_emisor, const std::string& destinatario,
                                           const std::string& texto) {
    ResultadoAccionCliente resultado;

    const auto emisor = jugadores.find(id_emisor);
    if (emisor == jugadores.end()) {
        return resultado;
    }

    const std::optional<uint32_t> id_destino = buscar_id_por_nombre(destinatario);
    if (!id_destino) {
        resultado.a_jugador(id_emisor, MensajeChat{TipoChat::ERROR, "ERROR",
                                                   "No se encontro al jugador " + destinatario});
        return resultado;
    }

    const MensajeChat privado{TipoChat::PRIVADO, emisor->second.get_nombre(),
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
    if (id_emisor == id_destinatario || jugadores.find(id_emisor) == jugadores.end() ||
        jugadores.find(id_destinatario) == jugadores.end()) {
        resultado.a_jugador(id_emisor, MensajeChat{TipoChat::ERROR, "ERROR",
                                                   "No se encontró al jugador destino."});
        return resultado;
    }
    if (regalos_pendientes.count(id_destinatario) > 0) {
        resultado.a_jugador(id_emisor,
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "Ese jugador ya tiene un regalo pendiente de responder."});
        return resultado;
    }
    Jugador& emisor = jugadores.at(id_emisor);
    const Jugador& destinatario = jugadores.at(id_destinatario);
    if (!estan_cerca_para_regalo(emisor, destinatario)) {
        resultado.a_jugador(id_emisor, MensajeChat{TipoChat::ERROR, "ERROR", MSG_REGALO_LEJOS});
        return resultado;
    }
    const std::optional<Casillero> retirado = emisor.retirar_objeto(casillero, cantidad);
    if (!retirado) {
        resultado.a_jugador(id_emisor,
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "El casillero seleccionado está vacío o es inválido."});
        return resultado;
    }
    if (!es_regalable(retirado->objeto)) {
        emisor.guardar_objeto(retirado->objeto, retirado->calidad, retirado->cantidad);
        resultado.a_jugador(id_emisor,
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "Las herramientas de trabajo no se pueden regalar."});
        return resultado;
    }

    regalos_pendientes[id_destinatario] =
            RegaloPendiente{id_emisor, retirado->objeto, retirado->calidad, retirado->cantidad};
    const InfoObjeto& info = registro_objetos[retirado->objeto];
    resultado.a_jugador(id_destinatario,
                        RegaloRecibidoMensaje{id_emisor, retirado->objeto, retirado->calidad,
                                              retirado->cantidad});
    resultado.a_jugador(
        id_destinatario,
        MensajeChat{TipoChat::SISTEMA, EMISOR_REGALO,
            emisor.get_nombre() + MSG_REGALO_OFERTA + std::to_string(retirado->cantidad) + 
            " x " + info.nombre + MSG_REGALO_RESPONDER});
    resultado.a_jugador(id_emisor, InventarioActualizadoMensaje{emisor.get_inventario_dto()});
    resultado.a_jugador(id_emisor, MensajeChat{TipoChat::SISTEMA, EMISOR_REGALO,
        MSG_REGALO_ESPERANDO + destinatario.get_nombre() + "."});
    return resultado;
}

ResultadoAccionCliente Juego::responder_regalo(uint32_t id_destinatario, uint32_t id_emisor,
                                               bool es_aceptado) {
    ResultadoAccionCliente resultado;

    auto it = regalos_pendientes.find(id_destinatario);
    if (it == regalos_pendientes.end() || it->second.id_emisor != id_emisor) {
        MensajeChat msj_error{
                TipoChat::ERROR, "ERROR",
                "Este jugador no tiene ningun solicitud de regalo pendiente a responder."};
        resultado.a_jugador(id_destinatario, msj_error);
        return resultado;
    }

    RegaloPendiente regalo = it->second;
    auto& destinatario = jugadores.at(id_destinatario);
    auto& emisor = jugadores.at(id_emisor);

    if (es_aceptado) {
        bool hay_lugar = destinatario.tiene_lugar_para_objeto(regalo.objeto, regalo.calidad,
                                                              regalo.cantidad);

        if (hay_lugar) {
            destinatario.guardar_objeto(regalo.objeto, regalo.calidad, regalo.cantidad);
            resultado.a_jugador(id_destinatario,
                                InventarioActualizadoMensaje{destinatario.get_inventario_dto()});
        } else {
            emisor.guardar_objeto(regalo.objeto, regalo.calidad, regalo.cantidad);
            es_aceptado = false;

            resultado.a_jugador(id_emisor,
                                InventarioActualizadoMensaje{emisor.get_inventario_dto()});

            std::string texto_error = "Tu inventario esta lleno. El regalo fue devuelto a " +
                                      emisor.get_nombre() + ".";
            MensajeChat msj_error{TipoChat::ERROR, "ERROR", texto_error};
            resultado.a_jugador(id_destinatario, msj_error);
        }
    } else {
        emisor.guardar_objeto(regalo.objeto, regalo.calidad, regalo.cantidad);
        resultado.a_jugador(id_emisor, InventarioActualizadoMensaje{emisor.get_inventario_dto()});
    }

    ResultadoRegaloMensaje resultado_msj{es_aceptado, destinatario.get_nombre()};
    resultado.a_jugador(id_emisor, resultado_msj);

    regalos_pendientes.erase(it);

    return resultado;
}

ResultadoAccionCliente Juego::interactuar(uint32_t id_jugador, uint16_t x_tile, uint16_t y_tile) {
    ResultadoAccionCliente resultado;

    auto it = jugadores.find(id_jugador);
    if (it == jugadores.end()) {
        return resultado;
    }
    Jugador& jugador = it->second;

    MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());
    if (!mundo) {
        return resultado;
    }

    mundo->interactuar_con(jugador, x_tile, y_tile, resultado);
    if (jugador.esta_inconsciente()) {
        resultado.a_jugador(jugador.get_id(), JugadorInconscienteMensaje{});    
    }
    return resultado;
}

// Modularizar
ResultadoAccionCliente Juego::usar_objeto(uint32_t id_jugador, uint8_t casillero,
    uint16_t x_tile, uint16_t y_tile) {
    ResultadoAccionCliente resultado;
    const auto it = jugadores.find(id_jugador);
    if (it == jugadores.end()) {
        return resultado;
    }
    
    Jugador& jugador = it->second;
    MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());
    if (!mundo || jugador.esta_inconsciente() || jugador.esta_durmiendo()) {
        return resultado;
    }
    const std::optional<Casillero> slot = jugador.get_objeto_usado(casillero);
    const TipoObjeto en_mano = slot ? slot->objeto : TipoObjeto::NINGUNO;

     // Si tengo algo regalable en la mano y clickeo a otro jugador, es un regalo
    if (es_regalable(en_mano)) {
        const std::optional<uint32_t> destinatario =
                buscar_jugador_en_tile(jugador, x_tile, y_tile);
        if (destinatario) {
            return ofrecer_regalo(id_jugador, *destinatario, casillero, CANTIDAD_REGALO);
        }
    }

    // Si hay un objeto en el tile y lo que tengo en la mano no es lo que lo afecta:
    const Interactuable* objetivo = mundo->interactuable_en_tile(x_tile, y_tile);
    if (objetivo != nullptr && !objetivo->responde_a_herramienta(en_mano)) {
        mundo->interactuar_con(jugador, x_tile, y_tile, resultado);
        return resultado;
    }

    // si tengo la mano vacía y nada con qué interactuar no pasa nada
    if (!slot) {
        return resultado;
    }

    const Herramienta* herramienta = registro_objetos.get_herramienta(slot->objeto);
    if (herramienta != nullptr) {
        jugador.usar_herramienta(*herramienta, x_tile, y_tile, *mundo, resultado);
        return resultado;
    }
    if (jugador.esta_inconsciente()) {
        resultado.a_jugador(jugador.get_id(), JugadorInconscienteMensaje{});    
    }
    switch (slot->objeto) {
        case TipoObjeto::SEMILLA_FRUTILLA:
        case TipoObjeto::SEMILLA_CEBOLLA_VERDEO:
        case TipoObjeto::SEMILLA_PAPA:
        case TipoObjeto::SEMILLA_CALABAZA:
            mundo->plantar_en(jugador, casillero, slot->objeto, x_tile, y_tile, resultado);
            return resultado;
        case TipoObjeto::COFRE:
        case TipoObjeto::DECO_BARRIL_ARMAS:
        case TipoObjeto::DECO_FLOR_1:
        case TipoObjeto::DECO_FLOR_2:
        case TipoObjeto::DECO_CUADRO_1:
        case TipoObjeto::DECO_CUADRO_2:
        case TipoObjeto::DECO_PINO:
        case TipoObjeto::DECO_ESTATUA_ESQUELETO:
        case TipoObjeto::DECO_CUADRO_3:
        case TipoObjeto::DECO_ESTATUA_GATO:
        case TipoObjeto::DECO_CUADRO_CALAMAR:
        case TipoObjeto::DECO_ESTATUA:
            mundo->colocar_decoracion(jugador, casillero, slot->objeto, x_tile, y_tile, jugadores, resultado);
            return resultado;
        default:
            return resultado;  // cualquier otro objeto en la mano no tiene acción
    }
}

ResultadoAccionCliente Juego::depositar_en_cofre(uint32_t id_jugador, uint32_t id_cofre,
    uint8_t casillero, uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    const auto it = jugadores.find(id_jugador);
    if (it == jugadores.end()) {
        return resultado;
    }
    Jugador& jugador = it->second;
    MundoMapa* mundo_p = gestor_mundos.get_mundo(jugador.get_mapa());
    if (!mundo_p) {
        return resultado;
    }
    MundoMapa& mundo = *mundo_p;

    Interactuable* objeto = mundo.get_interactuable_por_id(id_cofre);
    if (objeto == nullptr) {
        resultado.a_jugador(id_jugador,
            MensajeChat{TipoChat::ERROR, "ERROR", "El cofre no existe."});
        return resultado;
    }
    if (!jugador.esta_al_alcance(objeto->get_hitbox())) {
        resultado.a_jugador(id_jugador, MensajeChat{TipoChat::ERROR, "ERROR",
            "Estás demasiado lejos del cofre."});
        return resultado;
    }
    objeto->recibir_deposito(jugador, casillero, cantidad, resultado);
    return resultado;
}

ResultadoAccionCliente Juego::retirar_de_cofre(uint32_t id_jugador, uint32_t id_cofre,
    uint8_t casillero, uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    const auto it = jugadores.find(id_jugador);
    if (it == jugadores.end()) {
        return resultado;
    }
    Jugador& jugador = it->second;

    MundoMapa* mundo_p = gestor_mundos.get_mundo(jugador.get_mapa());
    if (!mundo_p) {
        return resultado;
    }
    MundoMapa& mundo = *mundo_p;

    Interactuable* objeto = mundo.get_interactuable_por_id(id_cofre);
    if (objeto == nullptr) {
        resultado.a_jugador(id_jugador,
        MensajeChat{TipoChat::ERROR, "ERROR", "El cofre no existe."});
        return resultado;
    }
    if (!jugador.esta_al_alcance(objeto->get_hitbox())) {
        resultado.a_jugador(id_jugador, MensajeChat{TipoChat::ERROR, "ERROR",
            "Estás demasiado lejos del cofre."});
        return resultado;
    }
    objeto->entregar_retiro(jugador, casillero, cantidad, resultado);
    return resultado;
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

JuegoSnapshot Juego::get_snapshot(const std::string& nombre_mapa) const {
    JuegoSnapshot snapshot;
    snapshot.dia_actual = reloj.get_dia();
    snapshot.hora_actual = reloj.get_hora();
    snapshot.minuto_actual = reloj.get_minuto();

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

std::vector<std::string> Juego::nombres_mapas() const {
    return gestor_mundos.nombres_mapas(); 
}

ResultadoAccionCliente Juego::actualizar(float delta_time) {
    ResultadoAccionCliente resultado;

    bool estaba_detenido = reloj.esta_detenido();
    reloj.actualizar(delta_time);

    // Si antes no estaba detenido y ahora si es porque se llego al fin del dia
    if (!estaba_detenido && reloj.esta_detenido()) {
        resultado.a_todos(FinDiaMensaje{
                "El día terminó. Son las 2:00 AM. Cliquee OK para empezar un nuevo día."});
        return resultado;
    }

    if (!reloj.esta_detenido()) {
        gestor_mundos.actualizar(delta_time, jugadores, resultado);
        procesar_avances_pelea(resultado); 
        if (todos_terminaron_el_dia()) {
            reloj.detener();
            resultado.a_todos(FinDiaMensaje{MSG_FIN_DIA_TODOS_DESCANSAN});
        }
    }

    return resultado;
}

ResultadoAccionCliente Juego::confirmar_fin_dia(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    // Solo tiene sentido si el dia termino y el jugador esta conectado
    if (!reloj.esta_detenido() || jugadores.find(id_jugador) == jugadores.end()) {
        return resultado;
    }
    confirmaron_fin_dia.insert(id_jugador);
    if (todos_confirmaron()) {
        empezar_nuevo_dia(resultado);
    }
    return resultado;
}

void Juego::empezar_nuevo_dia(ResultadoAccionCliente& resultado) {
    gestor_mundos.procesar_fin_de_dia(resultado);
    for (auto& [id, jugador]: jugadores) {
        despertar_jugador(jugador, resultado);
    }
    confirmaron_fin_dia.clear();
    if (beneficio_dinero_pendiente) {
        mercado = Mercado{PORCENTAJE_DESCUENTO_MERCADO, PORCENTAJE_VENTA_DOBLE};
        beneficio_dinero_pendiente = false;
    }
    reloj.empezar_nuevo_dia();
    resultado.realizar_guardado_partida();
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


// Solo se duerme de dia, con vida y dentro de la cabaña (el server no confia en el cliente)
ResultadoAccionCliente Juego::dormir(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    
    if (jugador == nullptr || jugador->esta_inconsciente() || reloj.esta_detenido()) {
        return resultado;
    }
    
    const MundoMapa* mundo = gestor_mundos.get_mundo(jugador->get_mapa());
    
    if (mundo == nullptr || !mundo->get_mapa().es_interior_cabana()) {
        return resultado;
    }
    
    jugador->dormir();
    resultado.a_jugador(id_jugador, MensajeChat{TipoChat::SISTEMA, EMISOR_CABANA, MSG_DORMIR_ACOSTADO});
    return resultado;
}

Jugador* Juego::buscar_jugador(uint32_t id) {
    const auto it = jugadores.find(id);
    return it == jugadores.end() ? nullptr : &it->second;
}

Interactuable* Juego::buscar_npc_de(Jugador& jugador, ResultadoAccionCliente& resultado) {
    
    const std::optional<uint32_t> id_npc = jugador.get_npc_actual();
    MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());
    Interactuable* npc = (id_npc && mundo) ? mundo->get_interactuable_por_id(*id_npc) : nullptr;
    
    if (npc == nullptr || npc->get_tipo() != TipoInteractuable::NPC) {
        jugador.dejar_de_hablar();
        resultado.a_jugador(jugador.get_id(),
            MensajeChat{TipoChat::ERROR, "ERROR", "Primero hacé click en un comerciante para hablarle."});
        return nullptr;
    }

    if (!jugador.esta_al_alcance(npc->get_hitbox())) {
        jugador.dejar_de_hablar();
        resultado.a_jugador(jugador.get_id(),
        MensajeChat{TipoChat::ERROR, "ERROR", "Estás muy lejos del comerciante. Acercate y hacele click."});
        return nullptr;
    }

    return npc;
}

ResultadoAccionCliente Juego::consultar_catalogo(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);

    if (jugador == nullptr) {
        return resultado;
    }

    Interactuable* npc = buscar_npc_de(*jugador, resultado);

    if (npc != nullptr) {
        npc->consultar_catalogo(*jugador, mercado, resultado);
    }

    return resultado;
}


void Juego::comprar_animales_a_marnie(Jugador& jugador, TipoObjeto animal, uint8_t cantidad, ResultadoAccionCliente& resultado) {
    if (cantidad == 0) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "Marnie", "La cantidad debe ser mayor que cero."});
        return;
    }

    MundoMapa* mundo = gestor_mundos.get_mundo(NOMBRE_MAPA_INICIAL);
    if (mundo == nullptr || !mundo->puede_agregar_animales(animal, cantidad)) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "Marnie", "No podes comprar esa cantidad. Revisa el limite de animales de tu granja."});
        return;
    }
    const uint32_t precio = registro_objetos[animal].precio_compra * cantidad *
        mercado.porcentaje_compra / DIVISOR_PORCENTAJE;
    if (!jugador.gastar_oro(precio)) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "Marnie", "No tenes suficiente oro. Necesitas " + std::to_string(precio) + " monedas."});
        return;
    }
    if (!mundo->agregar_animal(animal, cantidad)) {
        jugador.agregar_oro(precio);
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "Marnie", "No hay suficiente espacio libre en la granja."});
        return;
    }
    resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::NPC, "Marnie", "Compra exitosa: " + std::to_string(cantidad) + " animales por " + std::to_string(precio) + " monedas."});
    return;
}



ResultadoAccionCliente Juego::comprar_a_npc(uint32_t id_jugador, const std::string& item, uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador == nullptr) {
        return resultado;
    }
    Interactuable* npc = buscar_npc_de(*jugador, resultado);
    if (npc == nullptr) {
        return resultado;
    }
    const auto objeto = registro_objetos.buscar_por_nombre(item);
    if (!objeto) {
        resultado.a_jugador(jugador->get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "No existe ese objeto."});
        return resultado;
    }
    if (*objeto == TipoObjeto::VACA || *objeto == TipoObjeto::GALLINA) {
        if (npc->get_subtipo() != TipoObjeto::NPC_MARNIE) {
            resultado.a_jugador(jugador->get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "Solamente Marnie vende animales."});
            return resultado;
        }
        comprar_animales_a_marnie(*jugador, *objeto, cantidad, resultado);
        return resultado;
    }
    npc->comprar(*jugador, item, cantidad, mercado, resultado);
    return resultado;
}


void Juego::vender_animales_a_marnie(Jugador& jugador, Interactuable& npc, TipoObjeto animal, uint8_t cantidad, ResultadoAccionCliente& resultado) {
    if (npc.get_subtipo() != TipoObjeto::NPC_MARNIE) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "Solamente Marnie compra animales."});
        return;
    }
    if (cantidad == 0) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "Marnie", "La cantidad debe ser mayor que cero."});
        return;
    }
    MundoMapa* mundo = gestor_mundos.get_mundo(NOMBRE_MAPA_INICIAL);
    if (mundo == nullptr) {
        return;
    }
    const uint32_t precio = static_cast<uint32_t>(registro_objetos[animal].precio_venta) *
        cantidad * mercado.porcentaje_venta / DIVISOR_PORCENTAJE;
    if (!mundo->vender_animales(animal, cantidad, resultado)) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "Marnie", "No tenes suficientes animales de esa especie en la granja."});
        return;
    }
    jugador.agregar_oro(precio);
    resultado.a_jugador(jugador.get_id(),MensajeChat{TipoChat::NPC, "Marnie", "Venta exitosa: " + std::to_string(cantidad) + " animales por " + std::to_string(precio) + " monedas."});
}



ResultadoAccionCliente Juego::vender_a_npc(uint32_t id_jugador, const std::string& item, uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador == nullptr) {
        return resultado;
    }
    Interactuable* npc = buscar_npc_de(*jugador, resultado);
    if (npc == nullptr) {
        return resultado;
    }
    const auto objeto = registro_objetos.buscar_por_nombre(item);
    if (!objeto) {
        resultado.a_jugador(jugador->get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "No existe ese objeto."});
        return resultado;
    }
    if (*objeto == TipoObjeto::VACA || *objeto == TipoObjeto::GALLINA) {
        vender_animales_a_marnie(*jugador, *npc, *objeto, cantidad, resultado);
        return resultado;
    }
    npc->vender(*jugador, item, cantidad, mercado, resultado);

    return resultado;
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

bool Juego::es_regalable(TipoObjeto objeto) const {
    return registro_objetos.existe(objeto) && registro_objetos[objeto].es_regalable;
}

bool Juego::estan_cerca_para_regalo(const Jugador& uno, const Jugador& otro) const {
    return uno.get_mapa() == otro.get_mapa() &&
        uno.get_hitbox().distancia_a(otro.get_hitbox()) <= DISTANCIA_MAXIMA_REGALO;
}

// Devuelve el id de otro jugador (del mismo mapa) que pisa el tile clickeado
std::optional<uint32_t> Juego::buscar_jugador_en_tile(const Jugador& emisor, uint16_t x_tile, uint16_t y_tile) const {
    const Hitbox zona(Posicion(x_tile * TAMANIO_TILE, y_tile * TAMANIO_TILE), TAMANIO_TILE, TAMANIO_TILE);
    for (const auto& [id, jugador]: jugadores) {
        if (id != emisor.get_id() && jugador.get_mapa() == emisor.get_mapa() &&
            jugador.get_hitbox().colisiona_con(zona)) {
            return id;
        }
    }
    return std::nullopt;
}

void Juego::responder_cheat(const Jugador& jugador, TipoChat tipo, const std::string& texto, ResultadoAccionCliente& resultado) const {
    resultado.a_jugador(jugador.get_id(), MensajeChat{tipo, EMISOR_CHEAT, texto});
}

ResultadoAccionCliente Juego::aplicar_cheat(uint32_t id_jugador, const CheatMensaje& cheat) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador == nullptr) {
        return resultado;
    }
    switch (cheat.accion) {
        case AccionCheat::AGREGAR:
        case AccionCheat::QUITAR:
            cheat_modificar_recurso(*jugador, cheat, resultado);
            break;
        case AccionCheat::COMPLETAR:
            cheat_completar(*jugador, cheat.objetivo, resultado);
            break;
        case AccionCheat::CUIDAR:
            cheat_cuidar(*jugador, cheat.objetivo, resultado);
            break;
        default:
            throw std::invalid_argument("Cheat desconocido");
    }
    return resultado;
}

void Juego::cheat_modificar_recurso(Jugador& jugador, const CheatMensaje& cheat, ResultadoAccionCliente& resultado) {
    if (cheat.cantidad == 0 || cheat.cantidad > CANTIDAD_MAXIMA_CHAT) {
        responder_cheat(jugador, TipoChat::ERROR,
            MSG_CHEAT_CANTIDAD + std::to_string(CANTIDAD_MAXIMA_CHAT) + ".", resultado);
        return;
    }
    
    const bool es_agregado = (cheat.accion == AccionCheat::AGREGAR);
    switch (cheat.objetivo) {
        case ObjetivoCheat::ORO:
            if (es_agregado) {
                jugador.agregar_oro(cheat.cantidad);
            } else {
                jugador.quitar_oro(cheat.cantidad);
            }
            break;
        case ObjetivoCheat::VIDA:
            if (es_agregado) {
                jugador.agregar_vida(cheat.cantidad);
            } else {
                jugador.quitar_vida(cheat.cantidad);
            }
            break;
        case ObjetivoCheat::ENERGIA:
            if (es_agregado) {
                jugador.agregar_energia(cheat.cantidad);
            } else {
                jugador.quitar_energia(cheat.cantidad);
            }
            break;
        default:
            throw std::invalid_argument("Recurso invalido para el cheat");
    }
    responder_cheat(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}

void Juego::cheat_completar(Jugador& jugador, ObjetivoCheat objetivo, ResultadoAccionCliente& resultado) {
    switch (objetivo) {
        case ObjetivoCheat::NIVEL_MAZMORRA:
            cheat_pasar_de_nivel(jugador, resultado);
            break;
        case ObjetivoCheat::SET_PELEA:
            cheat_completar_set(jugador, IdSet::PELEA, resultado);
            break;
        case ObjetivoCheat::SET_MINERALES:
            cheat_completar_set(jugador, IdSet::METALES, resultado);
            break;
        case ObjetivoCheat::SET_CULTIVOS:
            cheat_completar_set(jugador, IdSet::CULTIVOS, resultado);
            break;
        case ObjetivoCheat::SET_ANIMALES:
            cheat_completar_set(jugador, IdSet::ANIMALES, resultado);
            break;
        case ObjetivoCheat::SET_DINERO:
            cheat_completar_set(jugador, IdSet::DINERO, resultado);
            break;
        case ObjetivoCheat::TODOS_LOS_SETS:
            cheat_completar_todos(jugador, resultado);
            break;
        case ObjetivoCheat::DIA:
            cheat_completar_dia(jugador, resultado);
            break;
        default:
            throw std::invalid_argument("Objetivo invalido para el cheat completar");
    }
}

void Juego::cheat_completar_set(Jugador& jugador, IdSet id_set, ResultadoAccionCliente& resultado) {
    if (centro_comunitario.esta_completo(id_set)) {
        responder_cheat(jugador, TipoChat::ERROR, MSG_CHEAT_SET_YA_COMPLETO, resultado);
        return;
    }
    centro_comunitario.completar(id_set);
    premiar_set_completado(id_set, resultado);
    responder_cheat(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}

void Juego::cheat_completar_todos(Jugador& jugador, ResultadoAccionCliente& resultado) {
    for (std::size_t i = 0; i < CANTIDAD_SETS; ++i) {
        const IdSet id_set = static_cast<IdSet>(i);
        if (!centro_comunitario.esta_completo(id_set)) {
            centro_comunitario.completar(id_set);
            premiar_set_completado(id_set, resultado);
        }
    }
    responder_cheat(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}

void Juego::cheat_completar_dia(Jugador& jugador, ResultadoAccionCliente& resultado) {
    for (auto& [id, j] : jugadores) {
        if (!j.esta_inconsciente()) {
            j.dormir();
        }
    }
    empezar_nuevo_dia(resultado);
    responder_cheat(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}

void Juego::cheat_pasar_de_nivel(Jugador& jugador, ResultadoAccionCliente& resultado) {
    MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());
    if (mundo == nullptr || !mundo->pasar_de_nivel()) {
        responder_cheat(jugador, TipoChat::ERROR, MSG_CHEAT_SIN_NIVEL, resultado);
        return;
    }
    responder_cheat(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}

void Juego::cheat_cuidar(Jugador& jugador, ObjetivoCheat objetivo, ResultadoAccionCliente& resultado) {
    MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());
    if (mundo == nullptr || !mundo->get_mapa().es_granja()) {
        responder_cheat(jugador, TipoChat::ERROR, MSG_CHEAT_FUERA_DE_GRANJA, resultado);
        return;
    }
    switch (objetivo) {
        case ObjetivoCheat::GRANJA_CULTIVOS:
            mundo->cuidar_todos(TipoInteractuable::CULTIVO, jugador, resultado);
            break;
        case ObjetivoCheat::GRANJA_ANIMALES:
            mundo->cuidar_todos(TipoInteractuable::ANIMAL, jugador, resultado);
            break;
        default:
            throw std::invalid_argument("Objetivo invalido para el cheat cuidar");
    }
    responder_cheat(jugador, TipoChat::SISTEMA, MSG_CHEAT_APLICADO, resultado);
}


DataPartida Juego::obtener_datos() const {
    DataPartida data;
    if (partida_guardada.has_value()) {
        data = *partida_guardada; 
    }
    data.dia_actual = reloj.get_dia();
    data.mapas = gestor_mundos.obtener_datos_mapas();
    data.sets_comunitarios = centro_comunitario.obtener_datos();

    for (const auto& [id, jugador] : jugadores) {
        DataJugador data_actual = jugador.obtener_data();
        bool actualizado = false;
        for (DataJugador& guardado : data.jugadores) {
            if (guardado.nombre == data_actual.nombre) {
                guardado = data_actual;
                actualizado = true;
                break;
            }
        }
        if (!actualizado) {
            data.jugadores.push_back(std::move(data_actual));
        }
    }

    return data;
}

std::optional<IdSet> Juego::buscar_set_de(Jugador& jugador, ResultadoAccionCliente& resultado) {
    const std::optional<uint32_t> id_mueble = jugador.get_npc_actual();
    MundoMapa* mundo = gestor_mundos.get_mundo(jugador.get_mapa());
    Interactuable* mueble = (id_mueble && mundo) ? mundo->get_interactuable_por_id(*id_mueble) : nullptr;
    const std::optional<IdSet> id_set = mueble ? mueble->get_set() : std::nullopt;
    
    if (!id_set) {
        jugador.dejar_de_hablar();
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", MSG_SET_SIN_MUEBLE});
        return std::nullopt;
    }
    
    if (!jugador.esta_al_alcance(mueble->get_hitbox())) {
        jugador.dejar_de_hablar();
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", MSG_SET_LEJOS});
        return std::nullopt;
    }

    return id_set;
}

ResultadoAccionCliente Juego::consultar_set(uint32_t id_jugador) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador == nullptr) {
        return resultado;
    }
    const std::optional<IdSet> id_set = buscar_set_de(*jugador, resultado);
    if (id_set) {
        resultado.a_jugador(id_jugador, MensajeChat{TipoChat::SISTEMA, EMISOR_CENTRO,
            centro_comunitario.describir(*id_set)});
    }
    return resultado;
}

uint32_t Juego::donar_al_set(Jugador& jugador, IdSet id_set, const std::string& item, uint32_t cantidad) {
    if (id_set == IdSet::DINERO) {
        return (item == NOMBRE_ITEM_MONEDAS) ? centro_comunitario.donar_monedas(jugador, cantidad) : 0;
    }
    const std::optional<TipoObjeto> objeto = registro_objetos.buscar_por_nombre(item);
    return objeto ? centro_comunitario.donar_objeto(jugador, id_set, *objeto, cantidad) : 0;
}

ResultadoAccionCliente Juego::agregar_a_set(uint32_t id_jugador, const std::string& item, uint16_t cantidad) {
    ResultadoAccionCliente resultado;
    Jugador* jugador = buscar_jugador(id_jugador);
    if (jugador == nullptr) {
        return resultado;
    }
    
    const std::optional<IdSet> id_set = buscar_set_de(*jugador, resultado);
    if (!id_set) {
        return resultado;
    }
    
    if (centro_comunitario.esta_completo(*id_set)) {
        resultado.a_jugador(id_jugador, MensajeChat{TipoChat::ERROR, "ERROR", MSG_SET_YA_COMPLETO});
        return resultado;
    }
    
    if (*id_set == IdSet::PELEA) {
        resultado.a_jugador(
            id_jugador, MensajeChat{TipoChat::ERROR, "ERROR", MSG_SET_SE_COMPLETA_PELEANDO});
        return resultado;
    }
    
    const uint32_t donado = donar_al_set(*jugador, *id_set, item, cantidad);
    if (donado == 0) {
        resultado.a_jugador(id_jugador, MensajeChat{TipoChat::ERROR, "ERROR", MSG_SET_NO_SIRVE});
        return resultado;
    }
    
    resultado.a_jugador(id_jugador, InventarioActualizadoMensaje{jugador->get_inventario_dto()});
    resultado.a_todos(MensajeChat{TipoChat::SISTEMA, EMISOR_CENTRO,
        jugador->get_nombre() + MSG_SET_DONO + std::to_string(donado) + " x " + item});
    
    if (centro_comunitario.esta_completo(*id_set)) {
        premiar_set_completado(*id_set, resultado);
    }
    return resultado;
}

// reparte el premio a todos
void Juego::premiar_set_completado(IdSet id_set, ResultadoAccionCliente& resultado) {
    resultado.a_todos(MensajeChat{TipoChat::SET_COMPLETADO, EMISOR_CENTRO,
        MSG_SET_COMPLETADO + centro_comunitario.get_nombre(id_set)});
    for (auto& [id, jugador]: jugadores) {
        entregar_premio(id_set, jugador, resultado);
    }

    if (id_set == IdSet::DINERO) {
        beneficio_dinero_pendiente = true;  // se activa al empezar el dia sig
    }
    
    if (centro_comunitario.todos_completos()) {
        resultado.a_todos(JuegoCompletadoMensaje{});
    }
}

void Juego::entregar_premio(IdSet id_set, Jugador& jugador, ResultadoAccionCliente& resultado) {
    switch (id_set) {
        case IdSet::CULTIVOS:
            premiar_semillas(jugador);
            break;
        case IdSet::METALES:
            jugador.agregar_oro(PREMIO_METALES_ORO);
            break;
        case IdSet::ANIMALES:
            premiar_animales(jugador);
            break;
        case IdSet::PELEA:
            jugador.mejorar_vida_y_energia();
            break;
        case IdSet::DINERO:
            break;  // el beneficio de precios empieza al dia sig
        default:
            throw std::invalid_argument("Set comunitario desconocido");
    }
    resultado.a_jugador(jugador.get_id(), InventarioActualizadoMensaje{jugador.get_inventario_dto()});
}

// Si no entran en el inventario se compensa con el precio de compra en oro
void Juego::premiar_semillas(Jugador& jugador) {
    const TipoObjeto semillas[] = {TipoObjeto::SEMILLA_FRUTILLA, TipoObjeto::SEMILLA_CEBOLLA_VERDEO,
        TipoObjeto::SEMILLA_PAPA, TipoObjeto::SEMILLA_CALABAZA};
    for (const TipoObjeto semilla: semillas) {
        if (!jugador.guardar_objeto(semilla, Calidad::BASE, PREMIO_SEMILLAS_POR_TIPO)) {
            jugador.agregar_oro(registro_objetos[semilla].precio_compra * PREMIO_SEMILLAS_POR_TIPO);
        }
    }
}

void Juego::premiar_animales(Jugador& jugador) {
    entregar_animales(jugador, TipoObjeto::VACA, PREMIO_VACAS);
    entregar_animales(jugador, TipoObjeto::GALLINA, PREMIO_GALLINAS);
}

// Si la granja ya esta al tope o no hay lugar se paga el precio del animal
void Juego::entregar_animales(Jugador& jugador, TipoObjeto especie, uint8_t cantidad) {
    MundoMapa* granja = gestor_mundos.get_mundo(NOMBRE_MAPA_INICIAL);
    if (granja != nullptr && granja->agregar_animal(especie, cantidad)) {
        return;
    }
    jugador.agregar_oro(registro_objetos[especie].precio_compra * cantidad);
}

void Juego::procesar_avances_pelea(ResultadoAccionCliente& resultado) {
    for (const AvancePelea& avance: gestor_mundos.recoger_avances_pelea()) {
        if (centro_comunitario.registrar_maximo(IdSet::PELEA, avance.indice_requisito, avance.valor)) {
            premiar_set_completado(IdSet::PELEA, resultado);
        }
    }
}
