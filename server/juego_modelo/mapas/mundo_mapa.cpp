#include "mundo_mapa.h"

#include <utility>

MundoMapa::MundoMapa(const Mapa& mapa, const std::string& nombre_mundo_mapa,
                     const ConfiguracionJuego& config, const RegistroObjetos& registro):
        mapa(mapa),
        config(config),
        registro(registro),
        nombre(nombre_mundo_mapa),
        rng(),
        objetos(),
        cofres(objetos),
        objetos_fijos(objetos),
        minerales(*this, objetos),
        trampas(*this, objetos),
        npcs(objetos, registro),
        items_suelo(nombre),
        decoraciones(this->mapa, registro, cofres),
        combate(*this, config, rng),
        granja(*this, objetos, config),
        colisiones(this->mapa, objetos, decoraciones, items_suelo, combate),
        caverna(*this, this->mapa, config, rng, objetos, objetos_fijos, minerales, trampas,
                combate, items_suelo) {
    caverna.inicializar();

    for (const SpawnNpc& spawn: this->mapa.get_spawns_npcs()) {
        npcs.agregar(spawn);
    }

    for (const SpawnSetComunitario& spawn: this->mapa.get_spawns_sets()) {
        objetos_fijos.agregar_mueble_set(spawn.id_set, spawn.zona);
    }
}

void MundoMapa::actualizar_jugadores(float delta_time,
                                     std::unordered_map<uint32_t, Jugador>& jugadores) {
    for (auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() != nombre) {
            continue;
        }

        jugador.actualizar_cooldown(delta_time);
        jugador.actualizar_defensa(delta_time);

        if (!jugador.esta_moviendose()) {
            continue;
        }

        const Posicion posicion_futura = jugador.calcular_proxima_posicion(delta_time);
        Hitbox hitbox_futura = jugador.get_hitbox();
        hitbox_futura.actualizar_posicion(posicion_futura);

        const Portal* portal = mapa.portal_en(hitbox_futura);
        if (portal != nullptr) {
            registrar_portal(*portal, jugador);
            continue;
        }

        if (!colisiones.jugador_puede_ocupar(hitbox_futura, jugador, jugadores)) {
            continue;
        }

        jugador.mover_a(posicion_futura);
    }
}

void MundoMapa::registrar_portal(const Portal& portal, const Jugador& jugador) {
    if (!portal.es_escalera) {
        cambios_mapa_pendientes.push_back(CambioPortalPendiente{
                jugador.get_id(), jugador.get_mapa(), portal.mapa_destino, portal.llegada});
        return;
    }
    caverna.solicitar_subida();
}

Hitbox MundoMapa::zona_de_tile(uint16_t x_tile, uint16_t y_tile) const {
    return Hitbox(Posicion(x_tile * TAMANIO_TILE, y_tile * TAMANIO_TILE), TAMANIO_TILE,
                  TAMANIO_TILE);
}

ObjetoMundo* MundoMapa::objeto_en_tile(uint16_t x_tile, uint16_t y_tile) {
    ObjetoMundo* obj = objetos.en_zona(zona_de_tile(x_tile, y_tile));
    if (obj != nullptr) {
        return obj;
    }
    const uint16_t tile_de_abajo = static_cast<uint16_t>(y_tile + 1);
    ObjetoMundo* debajo = objetos.en_zona(zona_de_tile(x_tile, tile_de_abajo));
    return (debajo != nullptr && npcs.buscar(debajo->id) != nullptr) ? debajo : nullptr;
}

void MundoMapa::enviar_accion(uint32_t id_personaje, AccionAnimada accion, Direccion direccion,
                              ResultadoAccionCliente& resultado) {
    resultado.a_mapa(nombre, AccionRealizadaMensaje{id_personaje, accion, direccion});
}

void MundoMapa::soltar_mineral_roto(TipoObjeto mineral, const Posicion& pos,
                                    const Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (mineral == TipoObjeto::LAPISLAZULI &&
        rng.evaluar_probabilidad(PROBABILIDAD_ROTURA_LAPISLAZULI)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::SISTEMA, EMISOR_MINA, MSG_LAPISLAZULI_ROTO});
        return;
    }

    items_suelo.soltar(mineral, 1, pos, resultado);

    if (mineral == TipoObjeto::PLATA && rng.evaluar_probabilidad(PROBABILIDAD_MANADA_ORCOS)) {
        combate.invocar_manada_orcos(jugador.get_hitbox(), resultado);
    }
}

void MundoMapa::actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,
                           ResultadoAccionCliente& resultado) {
    actualizar_jugadores(delta_time, jugadores);
    caverna.resolver(jugadores, resultado);
    granja.actualizar(delta_time, jugadores, resultado);
    trampas.actualizar(delta_time, jugadores, resultado);
    combate.actualizar(delta_time, jugadores, resultado);
    items_suelo.procesar_recoleccion(jugadores, resultado);
}

bool MundoMapa::atacar_en(const Hitbox& zona, const  Jugador& jugador, ResultadoAccionCliente& resultado) {
    return combate.atacar_en(zona, jugador, resultado);
}

bool MundoMapa::regar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    return granja.regar_en(zona, jugador, resultado);
}

bool MundoMapa::picar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    ObjetoMundo* obj = objetos.en_zona(zona);
    if (obj != nullptr && obj->trabajable != nullptr) {
        return obj->trabajable->trabajar(obj->id, TipoObjeto::PICO, jugador,
                                                         resultado);
    }
    return false;
}

bool MundoMapa::cavar_en(const Hitbox& zona, const  Jugador& jugador, ResultadoAccionCliente& resultado) {
    return granja.cavar_en(zona, jugador, resultado);
}

bool MundoMapa::plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla, uint16_t tile_x,
                           uint16_t tile_y, ResultadoAccionCliente& resultado) {
    return granja.plantar_en(jugador, casillero, semilla, tile_x, tile_y, resultado);
}

bool MundoMapa::colocar_decoracion(
        Jugador& jugador, uint8_t casillero, TipoObjeto tipo, uint16_t tile_x, uint16_t tile_y,
        const std::unordered_map<uint32_t, Jugador>& jugadores, ResultadoAccionCliente& resultado) {
    return decoraciones.colocar(jugador, casillero, tipo, tile_x, tile_y, jugadores, colisiones,
                                resultado);
}

void MundoMapa::interactuar_con(Jugador& jugador, uint16_t x_tile, uint16_t y_tile,
                                ResultadoAccionCliente& resultado) {
    const Hitbox zona = zona_de_tile(x_tile, y_tile);
    if (!jugador.esta_al_alcance(zona)) {
        resultado.envio_error_a(jugador.get_id(), MSG_LEJOS);
        return;
    }

    ObjetoMundo* obj = objeto_en_tile(x_tile, y_tile);
    if (obj != nullptr && obj->clickeable != nullptr) {
        obj->clickeable->interactuar(obj->id, jugador, resultado);
    }
}

bool MundoMapa::enemigo_puede_ocupar(
        const Hitbox& hitbox, const Enemigo& enemigo,
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return colisiones.enemigo_puede_ocupar(hitbox, enemigo, jugadores);
}

bool MundoMapa::es_zona_libre_de_obstaculos(const Hitbox& hitbox) const {
    return colisiones.esta_libre_de_obstaculos(hitbox);
}

void MundoMapa::establecer_suelo_tile(uint16_t tile_x, uint16_t tile_y, uint32_t nuevo_id_suelo,
                                      bool es_plantable) {
    mapa.establecer_suelo(tile_x, tile_y, nuevo_id_suelo, es_plantable);
}

bool MundoMapa::animal_puede_ocupar(
        const Hitbox& hitbox_animal, uint32_t id_animal_actual,
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return colisiones.animal_puede_ocupar(hitbox_animal, id_animal_actual, jugadores);
}

bool MundoMapa::puede_agregar_animales(TipoObjeto especie, uint8_t cantidad) const {
    return granja.puede_agregar_animales(especie, cantidad);
}

bool MundoMapa::agregar_animal(TipoObjeto especie, uint8_t cantidad) {
    return granja.agregar_animal(especie, cantidad);
}

bool MundoMapa::vender_animales(TipoObjeto especie, uint8_t cantidad,
                                ResultadoAccionCliente& resultado) {
    return granja.vender_animales(especie, cantidad, resultado);
}

void MundoMapa::procesar_fin_de_dia() {
    npcs.al_terminar_dia();
    granja.al_terminar_dia();
}

bool MundoMapa::pasar_de_nivel() { return caverna.solicitar_subida(); }

void MundoMapa::cuidar_cultivos(Jugador& jugador, ResultadoAccionCliente& resultado) {
    granja.cuidar_cultivos(jugador, resultado);
}

void MundoMapa::cuidar_animales(Jugador& jugador, ResultadoAccionCliente& resultado) {
    granja.cuidar_animales(jugador, resultado);
}

const std::string& MundoMapa::get_nombre() const { return nombre; }

const Mapa& MundoMapa::get_mapa() const { return mapa; }

uint32_t MundoMapa::get_nivel_actual() const { return caverna.get_nivel_actual(); }

void MundoMapa::cargar_datos(const DataMapa& datos) { persistencia.cargar(*this, datos); }

DataMapa MundoMapa::obtener_datos() const { return persistencia.exportar(*this); }

void MundoMapa::cargar_item_suelo(const DataItemSuelo& item) { items_suelo.cargar(item); }

void MundoMapa::cargar_cultivo(const DataCultivo& data) { granja.cargar_cultivo(data); }

void MundoMapa::cargar_animal(const DataAnimal& data) { granja.cargar_animal(data); }

void MundoMapa::cargar_cofre(const DataCofre& data) {
    const Hitbox hitbox(Posicion(data.x, data.y), TAMANIO_TILE, TAMANIO_TILE);
    cofres.cargar(hitbox, data);
}

void MundoMapa::cargar_cama(const DataCama& data) { objetos_fijos.cargar_cama(data); }

void MundoMapa::cargar_decoracion(const DataDecoracion& data) { decoraciones.cargar(data); }

void MundoMapa::presentar_a(uint32_t id_jugador, const Posicion& llegada,
                            ResultadoAccionCliente& resultado) const {
    resultado.a_jugador(id_jugador,
                        CambioMapaMensaje{mapa.get_dto(), llegada.get_x(), llegada.get_y()});
    for (const ObjetoAgregadoMensaje& objeto: get_objetos_agregados()) {
        resultado.a_jugador(id_jugador, objeto);
    }
}

void MundoMapa::soltar_item(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos,
                            ResultadoAccionCliente& resultado) {
    items_suelo.soltar(tipo, cantidad, pos, resultado);
}

Posicion MundoMapa::asignar_cama_a(const std::string& duenio, ResultadoAccionCliente& resultado) {
    const std::optional<Posicion> existente = objetos_fijos.punto_aparicion_cama(duenio);
    if (existente.has_value()) {
        return *existente;
    }

    for (const SpawnCama& spawn: mapa.get_spawns_camas()) {
        if (objetos.hay_en_zona(spawn.zona)) {
            continue;
        }
        const Posicion aparicion = colisiones.punto_aparicion_cama(spawn.zona);
        const uint32_t id_cama = objetos_fijos.agregar_cama(spawn.zona, duenio, aparicion);
        const Posicion pos_cama = spawn.zona.get_posicion();

        resultado.a_mapa(nombre, ObjetoAgregadoMensaje{id_cama, TipoObjeto::CAMA,
                                                       pos_cama.get_x(), pos_cama.get_y(),
                                                       EstadoObjeto::ETAPA_0});
        return aparicion;
    }
    return mapa.get_aparicion(0);
}

std::vector<CambioPortalPendiente> MundoMapa::get_cambios_mapa() {
    std::vector<CambioPortalPendiente> t_pendientes = std::move(cambios_mapa_pendientes);
    cambios_mapa_pendientes.clear();
    return t_pendientes;
}

std::vector<EnemigoDTO> MundoMapa::get_enemigos_dto() const {
    return combate.get_enemigos_dto();
}

std::vector<ProyectilDTO> MundoMapa::get_proyectiles_dto() const {
    return combate.get_proyectiles_dto();
}

std::vector<AnimalDTO> MundoMapa::get_animales_dto() const {
    return granja.get_animales_dto();
}

std::vector<ObjetoAgregadoMensaje> MundoMapa::get_objetos_agregados() const {
    std::vector<ObjetoAgregadoMensaje> lista;
    objetos.agregar_a_snapshot(lista);
    items_suelo.agregar_a_snapshot(lista);
    decoraciones.agregar_a_snapshot(lista);
    return lista;
}

bool MundoMapa::es_interaccion(uint16_t x_tile, uint16_t y_tile, TipoObjeto en_mano) {
    const ObjetoMundo* obj = objeto_en_tile(x_tile, y_tile);
    return obj != nullptr && (obj->trabajable == nullptr ||
                              !obj->trabajable->responde_a(obj->id, en_mano));
}

const ObjetosFijos& MundoMapa::get_objetos_fijos() const { return objetos_fijos; }

const GestorGranja& MundoMapa::get_granja() const { return granja; }

const GestorItemsSuelo& MundoMapa::get_items_suelo() const { return items_suelo; }

const GestorDecoraciones& MundoMapa::get_decoraciones() const { return decoraciones; }

std::vector<AvancePelea> MundoMapa::get_avances_pelea() {
    return combate.get_avances_pelea();
}

Cofres& MundoMapa::get_cofres() { return cofres; }

Npcs& MundoMapa::get_npcs() { return npcs; }

const Cofres& MundoMapa::get_cofres() const { return cofres; }

const ObjetoMundo* MundoMapa::buscar_objeto(uint32_t id) const { return objetos.buscar(id); }
