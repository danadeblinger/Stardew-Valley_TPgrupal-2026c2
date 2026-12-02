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
        trampas(nombre, objetos),
        npcs(objetos, registro),
        items_suelo(nombre),
        decoraciones(this->mapa, registro, cofres),
        colisiones(this->mapa, objetos, decoraciones, items_suelo),
        combate(this->mapa, nombre, colisiones, items_suelo, config, rng),
        minerales(nombre, objetos, items_suelo, combate, config, rng),
        granja(this->mapa, nombre, objetos, colisiones, items_suelo, config, registro),
        caverna(nombre, this->mapa, config, rng, objetos, objetos_fijos, minerales, trampas,
                combate, items_suelo) {
    caverna.inicializar();

    for (const SpawnNpc& spawn: this->mapa.get_spawns_npcs()) {
        npcs.agregar(spawn);
    }

    for (const SpawnSetComunitario& spawn: this->mapa.get_spawns_sets()) {
        objetos_fijos.agregar_mueble_set(spawn.id_set, spawn.zona);
    }
}

bool MundoMapa::jugador_puede_ocupar(const Hitbox& hitbox, const Jugador& jugador,
                                     const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return colisiones.esta_libre_de_obstaculos(hitbox) &&
           !combate.colisiona_con_enemigos(hitbox, nullptr) &&
           !colisiones.colisiona_con_jugadores(hitbox, &jugador, jugadores);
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

        if (!jugador_puede_ocupar(hitbox_futura, jugador, jugadores)) {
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

void MundoMapa::actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,
                           ResultadoAccionCliente& resultado) {
    actualizar_jugadores(delta_time, jugadores);

    // Si la caverna subio de nivel, los jugadores de este mapa ya fueron reubicados en los
    // puntos de aparicion. Se  manda el mapa nuevo con sus objetos
    if (caverna.resolver(jugadores, resultado)) {
        for (auto& [id, jugador]: jugadores) {
            if (jugador.get_mapa() == nombre) {
                presentar_a(id, jugador.get_hitbox().get_posicion(), resultado);
            }
        }
    }

    granja.actualizar(delta_time, jugadores, resultado);
    trampas.actualizar(delta_time, jugadores, resultado);
    combate.actualizar(delta_time, caverna.get_nivel_actual(), jugadores, resultado);
    items_suelo.procesar_recoleccion(jugadores, resultado);
}

bool MundoMapa::atacar_en(const Hitbox& zona, const Jugador& jugador,
                          ResultadoAccionCliente& resultado) {
    return combate.atacar_en(zona, jugador, resultado);
}

bool MundoMapa::trabajar_en(const Hitbox& zona, TipoObjeto herramienta, Jugador& jugador,
                            ResultadoAccionCliente& resultado) {
    ObjetoMundo* obj = objetos.en_zona(zona);
    if (obj == nullptr || obj->trabajable == nullptr) {
        return false;
    }
    return obj->trabajable->trabajar(obj->id, herramienta, jugador, resultado);
}

bool MundoMapa::cavar_en(const Hitbox& zona, const Jugador& jugador,
                         ResultadoAccionCliente& resultado) {
    return granja.cavar_en(zona, jugador, resultado);
}

bool MundoMapa::plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla, uint16_t tile_x,
                           uint16_t tile_y, ResultadoAccionCliente& resultado) {
    return granja.plantar_en(jugador, casillero, semilla, tile_x, tile_y, resultado);
}

bool MundoMapa::colocar_decoracion(Jugador& jugador, uint8_t casillero, TipoObjeto tipo,
                                   uint16_t tile_x, uint16_t tile_y,
                                   const std::unordered_map<uint32_t, Jugador>& jugadores,
                                   ResultadoAccionCliente& resultado) {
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

void MundoMapa::cargar_datos(const DataMapa& datos) {
    for (const DataTileModificado& t: datos.tiles_modificados) {
        mapa.establecer_suelo(t.x_tile, t.y_tile, t.id_suelo, t.plantable);
    }
    items_suelo.cargar_items(datos.items_suelo);
    granja.cargar_cultivos(datos.cultivos);
    granja.cargar_animales(datos.animales);
    cofres.cargar_cofres(datos.cofres);
    objetos_fijos.cargar_camas(datos.camas);
    decoraciones.cargar_decoraciones(datos.decoraciones);
}

DataMapa MundoMapa::obtener_datos() const {
    DataMapa datos;
    datos.nombre = nombre;
    datos.tiles_modificados = mapa.obtener_tiles_modificados();
    datos.cultivos = granja.obtener_datos_cultivos();
    datos.animales = granja.obtener_datos_animales();
    datos.cofres = cofres.obtener_datos();
    datos.camas = objetos_fijos.obtener_datos_camas();
    datos.items_suelo = items_suelo.obtener_datos();
    datos.decoraciones = decoraciones.obtener_datos();
    return datos;
}

void MundoMapa::presentar_a(uint32_t id_jugador, const Posicion& llegada,
                            ResultadoAccionCliente& resultado) const {
    resultado.a_jugador(id_jugador,
                        CambioMapaMensaje{mapa.get_dto(), llegada.get_x(), llegada.get_y()});
    for (const ObjetoAgregadoMensaje& objeto: get_objetos_agregados()) {
        resultado.a_jugador(id_jugador, objeto);
    }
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

        resultado.a_mapa(nombre, ObjetoAgregadoMensaje{id_cama, TipoObjeto::CAMA, pos_cama.get_x(),
                                                       pos_cama.get_y(), EstadoObjeto::ETAPA_0});
        return aparicion;
    }
    return mapa.get_aparicion(0);
}

std::vector<CambioPortalPendiente> MundoMapa::get_cambios_mapa() {
    std::vector<CambioPortalPendiente> t_pendientes = std::move(cambios_mapa_pendientes);
    cambios_mapa_pendientes.clear();
    return t_pendientes;
}

std::vector<EnemigoDTO> MundoMapa::get_enemigos_dto() const { return combate.get_enemigos_dto(); }

std::vector<ProyectilDTO> MundoMapa::get_proyectiles_dto() const {
    return combate.get_proyectiles_dto();
}

std::vector<AnimalDTO> MundoMapa::get_animales_dto() const { return granja.get_animales_dto(); }

std::vector<ObjetoAgregadoMensaje> MundoMapa::get_objetos_agregados() const {
    std::vector<ObjetoAgregadoMensaje> lista;
    objetos.agregar_a_snapshot(lista);
    items_suelo.agregar_a_snapshot(lista);
    decoraciones.agregar_a_snapshot(lista);
    return lista;
}

bool MundoMapa::es_interaccion(uint16_t x_tile, uint16_t y_tile, TipoObjeto en_mano) {
    const ObjetoMundo* obj = objeto_en_tile(x_tile, y_tile);
    return obj != nullptr &&
           (obj->trabajable == nullptr || !obj->trabajable->responde_a(obj->id, en_mano));
}

const ObjetosFijos& MundoMapa::get_objetos_fijos() const { return objetos_fijos; }

std::vector<AvancePelea> MundoMapa::get_avances_pelea() { return combate.get_avances_pelea(); }

Cofres& MundoMapa::get_cofres() { return cofres; }

Npcs& MundoMapa::get_npcs() { return npcs; }

const ObjetoMundo* MundoMapa::buscar_objeto(uint32_t id) const { return objetos.buscar(id); }
