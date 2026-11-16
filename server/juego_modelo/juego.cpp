#include "juego.h"

#include <cmath>

#include "server/juego_modelo/interactuables/cofre.h"

Juego::Juego(const GestorMapas& gestor_mapas, const RegistroObjetos& registro_objetos,
             const ConfiguracionJuego& config):
        gestor_mapas(gestor_mapas),
        registro_objetos(registro_objetos),
        config(config),
        reloj(config.get_minutos_por_dia()) {

    for (const auto& [nombre_mapa, mapa]: gestor_mapas.get_mapas()) {
        mundos_activos.try_emplace(nombre_mapa, mapa, config);
    }
}


bool Juego::hay_jugador_cerca(const Posicion& punto, const std::string& nombre_mapa) const {
    const float radio = TAMANIO_TILE;
    for (const auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() != nombre_mapa) {
            continue;
        }
        const Posicion& p = jugador.get_hitbox().get_posicion();
        if (std::hypot(p.get_x() - punto.get_x(), p.get_y() - punto.get_y()) < radio) {
            return true;
        }
    }
    return false;
}

Posicion Juego::elegir_spawn(const Mapa& mapa) const {
    for (std::size_t i = 0; i < mapa.cantidad_de_apariciones(); ++i) {
        const Posicion candidata = mapa.get_aparicion(i);
        if (!hay_jugador_cerca(candidata, mapa.obtener_nombre())) {
            return candidata;
        }
    }
    return mapa.get_aparicion(0);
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

            // Podriamos notificar al emisor por chat que el regalo fue devuelto??
        }
        regalos_pendientes.erase(it_destinatario);
    }

    // El jugador que se desconecta era el emisor (ofreció un regalo y el destinatario no respondió)
    for (auto it = regalos_pendientes.begin(); it != regalos_pendientes.end();) {
        if (it->second.id_emisor == id_jugador) {
            it = regalos_pendientes.erase(it);
            // Por ahora cuando se desconecta pierde tambien el objeto que queria regalar
            // asi que cuando implementemos persistencia tendriamos que persistirlo y que se guarde
            // en el inventario cuando se desconecte
        } else {
            ++it;
        }
    }
}

bool Juego::jugadores_estan_inconscientes() const {
    if (jugadores.empty()) {
        return false;
    }
    for (const auto& [id, jugador]: jugadores) {
        if (!jugador.esta_inconsciente()) {
            return false;
        }
    }
    return true;
}

bool Juego::todos_confirmaron() const {
    return !jugadores.empty() && confirmaron_fin_dia.size() == jugadores.size();
}

ResultadoAccionCliente Juego::crear_jugador(uint32_t id_jugador,
                                            const std::string& nombre_personaje) {
    const std::string& nombre_mapa = NOMBRE_MAPA_INICIAL;
    const Mapa& mapa = gestor_mapas.obtener_mapa(nombre_mapa);

    auto insercion = jugadores.try_emplace(
            id_jugador, id_jugador, elegir_spawn(mapa), nombre_personaje,
            static_cast<uint32_t>(rng.obtener_entre(ORO_INICIAL_MINIMO, ORO_INICIAL_MAXIMO)),
            config.get_jugador());
    Jugador& jugador = insercion.first->second;
    jugador.set_mapa(nombre_mapa);

    ResultadoAccionCliente resultado;
    resultado.a_jugador(id_jugador, JugadorCreadoMensaje{id_jugador, mapa.get_dto(),
                                                         jugador.get_inventario_dto()});

    const auto it_mundo = mundos_activos.find(nombre_mapa);

    if (it_mundo != mundos_activos.end()) {
        for (const ObjetoAgregadoMensaje& objeto: it_mundo->second.get_objetos_agregados()) {
            resultado.a_jugador(id_jugador, objeto);
        }
    }

    for (const auto& [otro_id_jugador, otro]: jugadores) {
        if (otro_id_jugador == id_jugador) {
            continue;
        }
        resultado.a_jugador(id_jugador, InfoJugadorMensaje{otro_id_jugador, otro.get_nombre()});
        resultado.a_jugador(otro_id_jugador, InfoJugadorMensaje{id_jugador, nombre_personaje});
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

    if (jugador != jugadores.end()) {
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
    const Casillero* objeto = jugador.get_objeto_usado(casillero);
    if (objeto == nullptr || objeto->objeto != TipoObjeto::ESPADA) {
        resultado.a_jugador(id_jugador, MensajeChat{TipoChat::ERROR, "ERROR",
                                                    "Necesitas tener la espada seleccionada."});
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

    const std::string& nombre_emisor = emisor->second.get_nombre();
    MensajeChat privado_destino{TipoChat::PRIVADO, nombre_emisor, texto};
    MensajeChat privado_copia_emisor{TipoChat::PRIVADO, nombre_emisor,
                                     "/@" + destinatario + " " + texto};
    resultado.a_jugador(id_emisor, privado_copia_emisor);
    resultado.a_jugador(*id_destino, privado_destino);
    return resultado;
}


ResultadoAccionCliente Juego::ofrecer_regalo(uint32_t id_emisor, uint32_t id_destinatario,
                                             uint8_t casillero, uint8_t cantidad) {
    ResultadoAccionCliente resultado;
    if (jugadores.find(id_emisor) == jugadores.end() ||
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

    auto& emisor = jugadores.at(id_emisor);

    // Falta validar cercania entre el emisor y receptor
    const std::optional<Casillero> retirado = emisor.retirar_objeto(casillero, cantidad);
    if (!retirado) {
        resultado.a_jugador(id_emisor,
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "El casillero seleccionado está vacío o es inválido."});
        return resultado;
    }
    if (!registro_objetos.existe(retirado->objeto) ||
        !registro_objetos[retirado->objeto].es_regalable) {
        emisor.guardar_objeto(retirado->objeto, retirado->calidad, retirado->cantidad);
        resultado.a_jugador(id_emisor,
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "Las herramientas de trabajo no se pueden regalar."});
        return resultado;
    }

    regalos_pendientes[id_destinatario] =
            RegaloPendiente{id_emisor, retirado->objeto, retirado->calidad, retirado->cantidad};
    resultado.a_jugador(id_destinatario,
                        RegaloRecibidoMensaje{id_emisor, retirado->objeto, retirado->calidad,
                                              retirado->cantidad});
    resultado.a_jugador(id_emisor, InventarioActualizadoMensaje{emisor.get_inventario_dto()});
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

    auto it_mundo = mundos_activos.find(jugador.get_mapa());
    if (it_mundo == mundos_activos.end()) {
        return resultado;
    }

    it_mundo->second.interactuar_con(jugador, x_tile, y_tile, resultado);

    return resultado;
}


ResultadoAccionCliente Juego::usar_objeto(uint32_t id_jugador, uint8_t casillero, uint16_t x_tile, uint16_t y_tile) {
    ResultadoAccionCliente resultado;
    const auto it = jugadores.find(id_jugador);
    if (it == jugadores.end()) {
        return resultado;
    }
    Jugador& jugador = it->second;
    const auto it_mundo = mundos_activos.find(jugador.get_mapa());
    if (it_mundo == mundos_activos.end() || jugador.esta_inconsciente()) {
        return resultado;
    }
    const Casillero* slot = jugador.get_objeto_usado(casillero);
    // Si el casillero esta vacio, el clic izquierdo sirve para cosechar.
    if (slot == nullptr || slot->esta_vacio()) {
        it_mundo->second.interactuar_con(jugador, x_tile, y_tile, resultado);
        return resultado;
    }
    const Herramienta* herramienta = registro_objetos.get_herramienta(slot->objeto);
    if (herramienta == nullptr) {
        switch (slot->objeto) {
            case TipoObjeto::SEMILLA_FRUTILLA:
            case TipoObjeto::SEMILLA_CEBOLLA_VERDEO:
            case TipoObjeto::SEMILLA_PAPA:
            case TipoObjeto::SEMILLA_CALABAZA:
                it_mundo->second.plantar_en(
                        jugador, casillero, slot->objeto, x_tile, y_tile, resultado);
                return resultado;

            default:
                resultado.a_jugador(
                        id_jugador,
                        MensajeChat{TipoChat::ERROR, "ERROR",
                                    "Ese objeto no se puede usar aca."});
                return resultado;
        }
    }
    jugador.usar_herramienta(*herramienta, x_tile, y_tile, it_mundo->second, resultado);

    return resultado;
}


ResultadoAccionCliente Juego::depositar_en_cofre(uint32_t id_jugador, uint32_t id_cofre,
                                                 uint8_t casillero, uint8_t cantidad) {
    ResultadoAccionCliente resultado;

    auto it = jugadores.find(id_jugador);
    if (it == jugadores.end()) {
        return resultado;
    }
    Jugador& jugador = it->second;
    auto it_mundo = mundos_activos.find(jugador.get_mapa());
    if (it_mundo == mundos_activos.end()) {
        return resultado;
    }
    MundoMapa& mundo = it_mundo->second;

    Cofre* cofre = mundo.get_cofre(id_cofre);

    if (!cofre) {
        resultado.a_jugador(id_jugador,
                            MensajeChat{TipoChat::ERROR, "ERROR", "El cofre no existe."});
        return resultado;
    }
    if (!jugador.esta_al_alcance(cofre->get_hitbox())) {
        resultado.a_jugador(id_jugador, MensajeChat{TipoChat::ERROR, "ERROR",
                                                    "Estás demasiado lejos del cofre."});
        return resultado;
    }
    if (!cofre->pertenece_a(jugador.get_nombre())) {
        resultado.a_jugador(id_jugador,
                            MensajeChat{TipoChat::ERROR, "ERROR", "Este cofre no te pertenece."});
        return resultado;
    }

    const std::optional<Casillero> retirado = jugador.retirar_objeto(casillero, cantidad);
    if (!retirado) {
        resultado.a_jugador(id_jugador,
                            MensajeChat{TipoChat::ERROR, "ERROR",
                                        "El casillero está vacío o no tiene esa cantidad."});
        return resultado;
    }
    if (!cofre->guardar(jugador.get_nombre(), retirado->objeto, retirado->calidad,
                        retirado->cantidad)) {
        jugador.guardar_objeto(retirado->objeto, retirado->calidad, retirado->cantidad);
        resultado.a_jugador(id_jugador,
                            MensajeChat{TipoChat::ERROR, "ERROR", "El cofre está lleno."});
        return resultado;
    }

    resultado.a_jugador(id_jugador, CofreAbiertoMensaje{cofre->get_dto()});
    resultado.a_jugador(id_jugador, InventarioActualizadoMensaje{jugador.get_inventario_dto()});
    return resultado;
}

ResultadoAccionCliente Juego::retirar_de_cofre(uint32_t id_jugador, uint32_t id_cofre,
                                               uint8_t casillero, uint8_t cantidad) {
    ResultadoAccionCliente resultado;

    auto it = jugadores.find(id_jugador);
    if (it == jugadores.end()) {
        return resultado;
    }
    Jugador& jugador = it->second;
    auto it_mundo = mundos_activos.find(jugador.get_mapa());
    if (it_mundo == mundos_activos.end()) {
        return resultado;
    }
    MundoMapa& mundo = it_mundo->second;

    Cofre* cofre = mundo.get_cofre(id_cofre);
    if (!cofre) {
        resultado.a_jugador(id_jugador,
                            MensajeChat{TipoChat::ERROR, "ERROR", "El cofre no existe."});
        return resultado;
    }

    if (!jugador.esta_al_alcance(cofre->get_hitbox())) {
        resultado.a_jugador(id_jugador, MensajeChat{TipoChat::ERROR, "ERROR",
                                                    "Estás demasiado lejos del cofre."});
        return resultado;
    }

    const std::optional<Casillero> retirado =
            cofre->retirar(jugador.get_nombre(), casillero, cantidad);
    if (!retirado) {
        resultado.a_jugador(
                id_jugador,
                MensajeChat{
                        TipoChat::ERROR, "ERROR",
                        "No se pudo retirar: casillero vacío, cantidad inválida o cofre ajeno."});
        return resultado;
    }
    if (!jugador.guardar_objeto(retirado->objeto, retirado->calidad, retirado->cantidad)) {
        cofre->guardar(jugador.get_nombre(), retirado->objeto, retirado->calidad,
                       retirado->cantidad);
        resultado.a_jugador(id_jugador,
                            MensajeChat{TipoChat::ERROR, "ERROR", "Tu inventario está lleno."});
        return resultado;
    }

    resultado.a_jugador(id_jugador, CofreAbiertoMensaje{cofre->get_dto()});
    resultado.a_jugador(id_jugador, InventarioActualizadoMensaje{jugador.get_inventario_dto()});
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
    for (const auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() == nombre_mapa) {
            snapshot.jugadores.push_back(jugador.get_jugador_dto());
        }
    }
    const auto it = mundos_activos.find(nombre_mapa);
    if (it != mundos_activos.end()) {
        snapshot.enemigos = it->second.get_enemigos_dto();
        snapshot.proyectiles = it->second.get_proyectiles_dto();
        snapshot.animales = it->second.get_animales_dto();
    }
    return snapshot;
}

std::vector<std::string> Juego::nombres_mapas() const {
    std::vector<std::string> nombres;
    nombres.reserve(mundos_activos.size());
    for (const auto& [nombre, mundo]: mundos_activos) {
        nombres.push_back(nombre);
    }
    return nombres;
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
        for (auto& [nombre_mapa, mundo]: mundos_activos) {
            mundo.actualizar(delta_time, jugadores, resultado);
        }

        if (jugadores_estan_inconscientes()) {
            reloj.detener();
            resultado.a_todos(
                    FinDiaMensaje{"El día terminó porque todos los jugadores están inconscientes. "
                                  "Cliquee OK para empezar un nuevo día."});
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
    for (auto& [nombre, mundo]: mundos_activos) {
        mundo.procesar_fin_de_dia(resultado);
    }
    for (auto& [id, jugador]: jugadores) {
        jugador.despertar();
        const Mapa& mapa = gestor_mapas.obtener_mapa(jugador.get_mapa());
        jugador.mover_a(elegir_spawn(mapa));
    }
    confirmaron_fin_dia.clear();
    reloj.empezar_nuevo_dia();
}
