#include "mundo_mapa.h"

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>
#include <cstdint>
#include <cmath>

#include "generador_nivel.h"
#include "server/juego_modelo/RNG.h"
#include "server/juego_modelo/interactuables/cofre.h"

MundoMapa::MundoMapa(const Mapa& mapa, const std::string& nombre_mundo_mapa,
                     const ConfiguracionJuego& config, const RegistroObjetos& registro):
        mapa(mapa),
        config(config),
        registro(registro),
        nombre(nombre_mundo_mapa),
        rng(),
        id_item(INICIO_ID_ITEM),
        id_decoracion(INICIO_ID_DECORACION),
        nivel_actual(NIVEL_INICIAL_CAVERNA),
        habia_jugadores(false),
        subir_nivel_pendiente(false),
        fabrica(config, registro, rng),
        combate(*this, config, rng),
        granja(*this, interactuables) {
    if (mapa.es_caverna()) {
        cargar_nivel();
    } else {
        instanciar(NivelGenerado{mapa.get_spawns_enemigos(), mapa.get_spawns_trampas(),
                                 mapa.get_spawns_cofres(), mapa.get_spawns_minerales()});
    }

    for (const SpawnNpc& spawn: mapa.get_spawns_npcs()) {
        agregar_interactuable(fabrica.crear_npc(spawn));
    }

    for (const SpawnSetComunitario& spawn: mapa.get_spawns_sets()) {
        agregar_interactuable(fabrica.crear_mueble_set(spawn));
    }
}



void MundoMapa::actualizar_jugadores(float delta_time, Jugadores& jugadores) {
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


void MundoMapa::actualizar_interactuables(float delta_time, const Jugadores& jugadores ,ResultadoAccionCliente& resultado) {
    for (auto& [id, interactuable]: interactuables) {
        interactuable->actualizar(delta_time, *this, jugadores, resultado);
    }
}

void MundoMapa::limpiar_eliminados(ResultadoAccionCliente& resultado) {
    for (auto it = interactuables.begin(); it != interactuables.end();) {
        if (it->second->debe_ser_eliminado()) {
            resultado.a_mapa(nombre, ObjetoEliminadoMensaje{it->second->get_id()});
            it = interactuables.erase(it);
        } else {
            ++it;
        }
    }
}

void MundoMapa::procesar_recoleccion_items(Jugadores& jugadores,
                                           ResultadoAccionCliente& resultado) {
    for (auto it = items_en_suelo.begin(); it != items_en_suelo.end();) {
        const ItemSuelo& item = it->second;
        bool recolectado = false;

        for (auto& [id_jugador, jugador]: jugadores) {
            if (jugador.get_mapa() != nombre || jugador.esta_inconsciente() ||
                !jugador.get_hitbox().colisiona_con(item.hitbox)) {
                continue;
            }

            if (item.tipo == TipoObjeto::MONEDA_ORO) {
                jugador.agregar_oro(item.cantidad);
                recolectado = true;
            } else if (jugador.guardar_objeto(item.tipo, Calidad::BASE, item.cantidad)) {
                resultado.a_jugador(jugador.get_id(),
                                    InventarioActualizadoMensaje{jugador.get_inventario_dto()});
                recolectado = true;
            }

            if (recolectado) {
                break;
            }
        }

        if (recolectado) {
            resultado.a_mapa(nombre, ObjetoEliminadoMensaje{item.id});
            it = items_en_suelo.erase(it);
        } else {
            ++it;
        }
    }
}

void MundoMapa::aplicar_danio_de_objetos(Jugadores& jugadores, ResultadoAccionCliente& resultado) {
    for (auto& [id, interactuable]: interactuables) {
        if (interactuable->danio_actual() > 0) {
            golpear_jugadores_con(*interactuable, jugadores, resultado);
        }
    }
}

void MundoMapa::golpear_jugadores_con(Interactuable& objeto, Jugadores& jugadores,
                                      ResultadoAccionCliente& resultado) {
    for (auto& [id, jugador]: jugadores) {
        const bool esta_en_la_zona =
                jugador.get_mapa() == get_nombre() && !jugador.esta_inconsciente() &&
                objeto.get_hitbox().contiene(jugador.get_hitbox().get_centro());
        if (esta_en_la_zona && objeto.registrar_golpe(id)) {
            jugador.recibir_danio(objeto.danio_actual());
            enviar_accion(id, AccionAnimada::RECIBIR_GOLPE, jugador.get_direccion(), resultado);
        }
    }
}

bool MundoMapa::colisiona_con_interactuables(const Hitbox& hitbox, uint32_t id_ignorado) const {
    for (const auto& [id, interactuable]: interactuables) {
        if (id == id_ignorado) {
            continue;
        }
        if (interactuable->bloquea() && hitbox.colisiona_con(interactuable->get_hitbox())) {
            return true;
        }
    }
    return false;
}

bool MundoMapa::colisiona_con_jugadores(const Hitbox& hitbox, const Jugador* jugador_a_comparar,
                                        const Jugadores& jugadores) const {
    for (const auto& [id, jugador]: jugadores) {
        if (&jugador == jugador_a_comparar || jugador.get_mapa() != nombre) {
            continue;
        }
        // Si aparecieron en el mismo punto, los dejamos
        if (jugador_a_comparar != nullptr &&
            jugador_a_comparar->get_hitbox().colisiona_con(jugador.get_hitbox())) {
            continue;
        }
        if (hitbox.colisiona_con(jugador.get_hitbox())) {
            return true;
        }
    }
    return false;
}

bool MundoMapa::colisiona_con_decoraciones(const Hitbox& hitbox) const {
    for (const auto& [id, decoracion]: decoraciones) {
        if (!es_cuadro(decoracion.tipo) && hitbox.colisiona_con(decoracion.hitbox)) {
            return true;
        }
    }
    return false;
}

Hitbox MundoMapa::hitbox_de_objeto(TipoObjeto tipo, uint16_t x_tile, uint16_t y_tile) const {
    uint16_t ancho_px = TAMANIO_TILE;
    uint16_t alto_px = TAMANIO_TILE;

    if (registro.existe(tipo)) {
        const InfoObjeto& info = registro[tipo];
        ancho_px = info.ancho_px;
        alto_px = info.alto_px;
    }

    //En cliente se dibuja centrado en x y sobre en el borde inferior de y_tile hacia arriba
    const float pos_x = static_cast<float>(x_tile * TAMANIO_TILE) +  static_cast<float>(TAMANIO_TILE - static_cast<int>(ancho_px)) / 2.0F;
    const float pos_y = static_cast<float>((y_tile + 1) * TAMANIO_TILE) - static_cast<float>(alto_px);
    return Hitbox(Posicion(pos_x, pos_y), ancho_px, alto_px);
}


bool MundoMapa::jugador_puede_ocupar(const Hitbox& hitbox, const Jugador& jugador,
                                     const Jugadores& jugadores) const {
    return es_zona_libre_de_obstaculos(hitbox) &&
           !combate.colisiona_con_enemigos(hitbox, nullptr) &&
           !colisiona_con_jugadores(hitbox, &jugador, jugadores);
}

bool MundoMapa::enemigo_puede_ocupar(const Hitbox& hitbox, const Enemigo& enemigo,
                                     const Jugadores& jugadores) const {
    return es_zona_libre_de_obstaculos(hitbox) &&
           !combate.colisiona_con_enemigos(hitbox, &enemigo) &&
           !colisiona_con_jugadores(hitbox, nullptr, jugadores);
}

void MundoMapa::enviar_accion(uint32_t id_personaje, AccionAnimada accion, Direccion direccion,
                              ResultadoAccionCliente& resultado) {
    resultado.a_mapa(nombre, AccionRealizadaMensaje{id_personaje, accion, direccion});
}

Interactuable* MundoMapa::interactuable_en(const Hitbox& zona) {
    for (auto& [id, interactuable]: interactuables) {
        if (interactuable->get_hitbox().colisiona_con(zona)) {
            return interactuable.get();
        }
    }
    return nullptr;
}

void MundoMapa::entregar_mineral(const Interactuable& roca, const Jugador& jugador,
                                 ResultadoAccionCliente& resultado) {
    const TipoObjeto mineral = roca.get_subtipo();

    if (mineral == TipoObjeto::LAPISLAZULI &&
        rng.evaluar_probabilidad(PROBABILIDAD_ROTURA_LAPISLAZULI)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::SISTEMA, EMISOR_MINA, MSG_LAPISLAZULI_ROTO});
        return;
    }

    soltar_item(mineral, 1, roca.get_hitbox().get_posicion(), resultado);

    if (mineral == TipoObjeto::PLATA && rng.evaluar_probabilidad(PROBABILIDAD_MANADA_ORCOS)) {
        combate.invocar_manada_orcos(jugador.get_hitbox(), resultado);
    }
}

EstadoObjeto MundoMapa::estado_de_item(TipoObjeto tipo) const {
    return (tipo == TipoObjeto::MONEDA_ORO) ? EstadoObjeto::ETAPA_0 : EstadoObjeto::ETAPA_3;
}

void MundoMapa::instanciar(const NivelGenerado& nivel) {
    for (const SpawnEnemigo& spawn: nivel.enemigos) {
        combate.crear_enemigo(spawn);
    }
    for (const SpawnTrampa& spawn: nivel.trampas) {
        agregar_interactuable(fabrica.crear_trampa(spawn));
    }
    for (const SpawnCofre& spawn: nivel.cofres) {
        agregar_interactuable(fabrica.crear_cofre_mazmorra(spawn));
    }
    for (const SpawnMineral& spawn: nivel.minerales) {
        agregar_interactuable(fabrica.crear_mineral(spawn));
    }
}

void MundoMapa::cargar_nivel() {
    vaciar_nivel();
    GeneradorNivel generador(mapa);
    instanciar(generador.generar(nivel_actual));
    combate.cargar_nivel();
}

void MundoMapa::vaciar_nivel() {
    combate.limpiar();
    items_en_suelo.clear();
    interactuables.clear();
}

void MundoMapa::reiniciar_caverna() {
    nivel_actual = NIVEL_INICIAL_CAVERNA;
    combate.reiniciar_caverna();
    cargar_nivel();
}

// sube el nivel de todos los que estan en la caverna y los vuelve a poner en la entrada
void MundoMapa::subir_nivel(Jugadores& jugadores, ResultadoAccionCliente& resultado) {
    combate.subir_nivel();
    ++nivel_actual;
    cargar_nivel();
    std::size_t indice = 0;

    for (auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() != nombre) {
            continue;
        }
        const Posicion llegada = mapa.get_aparicion(indice % mapa.cantidad_de_apariciones());
        jugador.mover_a(llegada);
        presentar_a(jugador.get_id(), llegada, resultado);
        ++indice;
    }

    resultado.a_mapa(nombre,
                     MensajeChat{TipoChat::SISTEMA, EMISOR_CAVERNA,
                                 MSG_SUBIDA_NIVEL + std::to_string(nivel_actual)});
}

// si queda vacia se reinicia y si alguien pisa la escalera se sube de nivel
void MundoMapa::resolver_nivel_caverna(Jugadores& jugadores, ResultadoAccionCliente& resultado) {
    if (!mapa.es_caverna()) {
        return;
    }

    const bool hay_jugadores = hay_jugadores_en_mapa(jugadores);
    if (habia_jugadores && !hay_jugadores) {
        reiniciar_caverna();
    } else if (subir_nivel_pendiente) {
        subir_nivel(jugadores, resultado);
    }

    habia_jugadores = hay_jugadores;
    subir_nivel_pendiente = false;
}

void MundoMapa::registrar_portal(const Portal& portal, const Jugador& jugador) {
    if (!portal.es_escalera) {
        cambios_mapa_pendientes.push_back(CambioPortalPendiente{
                jugador.get_id(), jugador.get_mapa(), portal.mapa_destino, portal.llegada});
        return;
    }
    if (nivel_actual < NIVELES_CAVERNA) {
        subir_nivel_pendiente = true;
    }
}

bool MundoMapa::hay_jugadores_en_mapa(const Jugadores& jugadores) const {
    return std::any_of(jugadores.begin(), jugadores.end(), [this](const auto& entrada) {
        return entrada.second.get_mapa() == nombre;
    });
}

uint32_t MundoMapa::agregar_item_suelo(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos) {
    const Hitbox hitbox(pos, LADO_HITBOX_ITEM, LADO_HITBOX_ITEM);
    const uint32_t id = id_item++;
    items_en_suelo.emplace(id, ItemSuelo{id, tipo, cantidad, hitbox});
    return id;
}

bool MundoMapa::es_cuadro(TipoObjeto tipo) const {
    return tipo == TipoObjeto::DECO_CUADRO_1 || tipo == TipoObjeto::DECO_CUADRO_2 ||
           tipo == TipoObjeto::DECO_CUADRO_3 || tipo == TipoObjeto::DECO_CUADRO_CALAMAR;
}

bool MundoMapa::hay_objetos_en_lugar(const Hitbox& zona) const {
    for (const auto& [id, interactuable]: interactuables) {
        if (interactuable->get_hitbox().colisiona_con(zona)) {
            return true;
        }
    }
    for (const auto& [id, item]: items_en_suelo) {
        if (item.hitbox.colisiona_con(zona)) {
            return true;
        }
    }
    for (const auto& [id, decoracion]: decoraciones) {
        if (decoracion.hitbox.colisiona_con(zona)) {
            return true;
        }
    }
    return false;
}

bool MundoMapa::hay_jugadores_en_lugar(const Hitbox& zona, const Jugadores& jugadores) const {
    for (const auto& [id, jugador] : jugadores) {
        if (jugador.get_mapa() == nombre && jugador.get_hitbox().colisiona_con(zona)) {
            return true;
        }
    }
    return false;
}

Posicion MundoMapa::punto_aparicion_cama(const Hitbox& zona_cama) const {
    const Posicion pos = zona_cama.get_posicion();
    const float ancho = zona_cama.get_ancho();
    const float alto = zona_cama.get_alto();

    const Posicion candidatas[] = {
            Posicion(pos.get_x() - ANCHO_HITBOX_JUGADOR - 10, pos.get_y() + alto - ALTO_HITBOX_JUGADOR),
            Posicion(pos.get_x() + ancho + 10, pos.get_y() + alto - ALTO_HITBOX_JUGADOR),
            Posicion(pos.get_x(), pos.get_y() + alto + 10),
            Posicion(pos.get_x(), pos.get_y() - ALTO_HITBOX_JUGADOR - 10)};

    for (const Posicion& candidata: candidatas) {
        const Hitbox hitbox_jugador(candidata, ANCHO_HITBOX_JUGADOR, ALTO_HITBOX_JUGADOR);
        if (es_zona_libre_de_obstaculos(hitbox_jugador)) {
            return candidata;
        }
    }
    return mapa.get_aparicion(0);
}

// Bloquea la colocacion de una decoracion si: es el espacio de una futura cama o es el punto de aparicion de un jugador
bool MundoMapa::es_zona_reservada_cama(const Hitbox& zona) const {
    for (const SpawnCama& spawn: mapa.get_spawns_camas()) {
        if (spawn.zona.colisiona_con(zona)) {
            return true;
        }
        const Posicion despertar = punto_aparicion_cama(spawn.zona);
        const Hitbox zona_despertar(despertar, ANCHO_HITBOX_JUGADOR, ALTO_HITBOX_JUGADOR);
        if (zona_despertar.colisiona_con(zona)) {
            return true;
        }
    }
    return false;
}

uint32_t MundoMapa::crear_cama_en(const Hitbox& zona, const std::string& duenio,
                                  const Posicion& aparicion) {
    auto cama = fabrica.crear_cama(zona, duenio, aparicion);
    const uint32_t id_cama = cama->get_id();
    agregar_interactuable(std::move(cama));
    return id_cama;
}

bool MundoMapa::ubicacion_valida(TipoObjeto tipo, const Hitbox& zona) const {
    const Posicion pos = zona.get_posicion();

    const uint16_t x_ini = static_cast<uint16_t>(pos.get_x()) / TAMANIO_TILE;
    const uint16_t y_ini = static_cast<uint16_t>(pos.get_y()) / TAMANIO_TILE;
    const uint16_t x_fin =
            static_cast<uint16_t>(pos.get_x() + zona.get_ancho() - 1.0F) / TAMANIO_TILE;
    const uint16_t y_fin =
            static_cast<uint16_t>(pos.get_y() + zona.get_alto() - 1.0F) / TAMANIO_TILE;
    const bool cuadro = es_cuadro(tipo);

    for (uint16_t ty = y_ini; ty <= y_fin; ++ty) {
        for (uint16_t tx = x_ini; tx <= x_fin; ++tx) {
            if (!mapa.tile_esta_dentro_de_los_limites(tx, ty)) {
                return false;
            }
            const Tile& tile = mapa.get_tile(tx, ty);
            const bool pared = tile.id_suelo >= 186 && tile.id_suelo <= 246;
            if (cuadro) {
                if (!pared) {
                    return false;
                }
            } else if (tile.colision || pared || tile.plantable) {
                return false;
            }
        }
    }

    if (cuadro) {
        return true;
    }
    return !hay_objetos_en_lugar(zona) && !es_zona_reservada_cama(zona);
}



Hitbox MundoMapa::zona_de_tile(uint16_t x_tile, uint16_t y_tile) const {
    return Hitbox(Posicion(x_tile * TAMANIO_TILE, y_tile * TAMANIO_TILE), TAMANIO_TILE,
                  TAMANIO_TILE);
}



void MundoMapa::actualizar(float delta_time, Jugadores& jugadores,
                           ResultadoAccionCliente& resultado) {
    actualizar_jugadores(delta_time, jugadores);
    resolver_nivel_caverna(jugadores, resultado);
    actualizar_interactuables(delta_time, jugadores, resultado);
    aplicar_danio_de_objetos(jugadores, resultado);
    combate.actualizar(delta_time, jugadores, resultado);
    procesar_recoleccion_items(jugadores, resultado);
}

bool MundoMapa::atacar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    return combate.atacar_en(zona, jugador, resultado);
}

bool MundoMapa::regar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    return granja.regar_en(zona, jugador, resultado);
}

bool MundoMapa::picar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    Interactuable* objeto = interactuable_en(zona);
    if (!objeto || !objeto->picar(jugador, resultado)) {
        return false;
    }
    if (objeto->debe_ser_eliminado()) {
        entregar_mineral(*objeto, jugador, resultado);
        limpiar_eliminados(resultado);
    }
    return true;
}

bool MundoMapa::cavar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    return granja.cavar_en(zona, jugador, resultado);
}

bool MundoMapa::plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla, uint16_t tile_x,
                           uint16_t tile_y, ResultadoAccionCliente& resultado) {
    return granja.plantar_en(jugador, casillero, semilla, tile_x, tile_y, resultado);
}

bool MundoMapa::colocar_decoracion(Jugador& jugador, uint8_t casillero, TipoObjeto tipo,
    uint16_t tile_x, uint16_t tile_y, const Jugadores& jugadores, ResultadoAccionCliente& resultado) {
    if (!mapa.es_granja() && !mapa.es_interior_cabana()) {
        return false;
    }

    if (es_cuadro(tipo) && !mapa.es_interior_cabana()) {
        return false;
    }
    
    const Hitbox zona = hitbox_de_objeto(tipo, tile_x, tile_y);
    const Posicion posicion(static_cast<float>(tile_x * TAMANIO_TILE),
                            static_cast<float>(tile_y * TAMANIO_TILE));

    if (!ubicacion_valida(tipo, zona)) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR", "No podes colocar esa decoracion en ese lugar."});
        return false;
    }
    if (!jugador.esta_al_alcance(zona)) {
        return false;
    }
    if (hay_objetos_en_lugar(zona)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", "Ya hay un objeto en ese lugar."});
        return false;
    }
    if (hay_jugadores_en_lugar(zona, jugadores)) {
        resultado.a_jugador(
                jugador.get_id(),
                MensajeChat{TipoChat::ERROR, "ERROR", "No podés colocar un objeto encima tuyo."});
        return false;
    }
    if (!jugador.retirar_objeto(casillero, 1)) {
        return false;
    }

    resultado.a_jugador(jugador.get_id(), InventarioActualizadoMensaje{jugador.get_inventario_dto()});

    if (tipo == TipoObjeto::COFRE) {
        auto nuevo_cofre = std::make_unique<Cofre>(id_decoracion++, zona, jugador.get_nombre());
        const uint32_t id = nuevo_cofre->get_id();
        agregar_interactuable(std::move(nuevo_cofre));
        resultado.a_mapa(nombre, ObjetoAgregadoMensaje{id, TipoObjeto::COFRE, posicion.get_x(), posicion.get_y(), EstadoObjeto::ETAPA_0});
        return true;
    }

    const uint32_t id = agregar_decoracion(tipo, posicion, zona);
    resultado.a_mapa(nombre, ObjetoAgregadoMensaje{id, tipo, posicion.get_x(), posicion.get_y(), EstadoObjeto::ETAPA_0});
    return true;
}

uint32_t MundoMapa::agregar_decoracion(TipoObjeto tipo, const Posicion& pos, const Hitbox& zona) {
    const uint32_t id = id_decoracion++;
    decoraciones.emplace(id, ItemDecoracion{id, tipo, pos, zona});
    return id;
}


void MundoMapa::interactuar_con(Jugador& jugador, uint16_t x_tile, uint16_t y_tile,
                                ResultadoAccionCliente& resultado) {
    const Hitbox zona = zona_de_tile(x_tile, y_tile);

    if (!jugador.esta_al_alcance(zona)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", "Estás demasiado lejos."});
        return;
    }

    Interactuable* objeto = interactuable_en_tile(x_tile, y_tile);
    if (!objeto) {
        return;
    }

    objeto->interactuar(jugador, resultado);
    limpiar_eliminados(resultado);
}

void MundoMapa::agregar_interactuable(std::unique_ptr<Interactuable> objeto) {
    const uint32_t id = objeto->get_id();
    interactuables.emplace(id, std::move(objeto));
}

void MundoMapa::eliminar_interactuable(uint32_t id) {
    interactuables.erase(id);
}

Interactuable* MundoMapa::get_interactuable_por_id(uint32_t id) {
    auto it = interactuables.find(id);
    if (it != interactuables.end()) {
        return it->second.get();
    }
    return nullptr;
}

Interactuable* MundoMapa::interactuable_en_tile(uint16_t x_tile, uint16_t y_tile) {
    Interactuable* objeto = interactuable_en(zona_de_tile(x_tile, y_tile));
    if (objeto != nullptr) {
        return objeto;
    }
    // La cabeza de un npc esta en el tile de arriba
    const uint16_t tile_de_abajo = static_cast<uint16_t>(y_tile + 1);
    Interactuable* debajo = interactuable_en(zona_de_tile(x_tile, tile_de_abajo));
    if (debajo != nullptr && debajo->get_tipo() == TipoInteractuable::NPC) {
        return debajo;
    }
    return nullptr;
}

bool MundoMapa::es_zona_libre_de_obstaculos(const Hitbox& hitbox) const {
    return mapa.puede_ocupar(hitbox) && !colisiona_con_interactuables(hitbox) &&
           !colisiona_con_decoraciones(hitbox);
}
void MundoMapa::establecer_suelo_tile(uint16_t tile_x, uint16_t tile_y, uint32_t nuevo_id_suelo,
                                      bool es_plantable) {
    mapa.establecer_suelo(tile_x, tile_y, nuevo_id_suelo, es_plantable);
}

bool MundoMapa::animal_puede_ocupar(const Hitbox& hitbox_animal, uint32_t id_animal_actual, const Jugadores& jugadores) const {
    return granja.animal_puede_ocupar(hitbox_animal, id_animal_actual) &&  !colisiona_con_jugadores(hitbox_animal, nullptr, jugadores);
};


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

void MundoMapa::procesar_fin_de_dia(ResultadoAccionCliente& resultado) {
    for (auto& [id, interactuable]: interactuables) {
        interactuable->al_terminar_dia(resultado);
        interactuable->actualizar(0.0, *this, resultado);
    }
    limpiar_eliminados(resultado);
}

// cheat
bool MundoMapa::pasar_de_nivel() {
    if (!mapa.es_caverna() || nivel_actual >= NIVELES_CAVERNA) {
        return false;
    }
    subir_nivel_pendiente = true;
    return true;
}

void MundoMapa::cuidar_todos(TipoInteractuable tipo, Jugador& jugador,
                             ResultadoAccionCliente& resultado) {
    granja.cuidar_todos(tipo, jugador, resultado);
}

const std::string& MundoMapa::get_nombre() const { return nombre; }

const Mapa& MundoMapa::get_mapa() const { return mapa; }

uint32_t MundoMapa::get_nivel_actual() const { return nivel_actual; }

const std::unordered_map<uint32_t, ItemSuelo>& MundoMapa::get_items_suelo() const {
    return items_en_suelo;
}

const std::unordered_map<uint32_t, std::unique_ptr<Interactuable>>&
MundoMapa::get_interactuables() const {
    return interactuables;
}

void MundoMapa::cargar_datos(const DataMapa& datos) {
    persistencia.cargar(*this, datos);
}

DataMapa MundoMapa::obtener_datos() const {
    return persistencia.exportar(*this);
}

void MundoMapa::cargar_item_suelo(const DataItemSuelo& item) {
    agregar_item_suelo(item.tipo, item.cantidad, Posicion(item.x, item.y));
}

void MundoMapa::cargar_cultivo(const DataCultivo& data) {
    granja.cargar_cultivo(data);
}

void MundoMapa::cargar_animal(const DataAnimal& data) {
    granja.cargar_animal(data);
}

void MundoMapa::cargar_cofre(const DataCofre& data) {
    agregar_interactuable(fabrica.crear_cofre_guardado(data));
}

void MundoMapa::cargar_cama(const DataCama& data) {
    const Hitbox zona(Posicion(data.x, data.y), data.ancho, data.alto);
    crear_cama_en(zona, data.duenio, Posicion(data.despertar_x, data.despertar_y));
}


void MundoMapa::cargar_decoracion(const DataDecoracion& data) {
    const uint16_t tile_x = static_cast<uint16_t>(data.x) / TAMANIO_TILE;
    const uint16_t tile_y = static_cast<uint16_t>(data.y) / TAMANIO_TILE;
    const Posicion posicion(data.x, data.y);
    agregar_decoracion(data.tipo, posicion, hitbox_de_objeto(data.tipo, tile_x, tile_y));
}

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
    const uint32_t id = agregar_item_suelo(tipo, cantidad, pos);
    resultado.a_mapa(nombre, ObjetoAgregadoMensaje{id, tipo, pos.get_x(), pos.get_y(),
                                                   estado_de_item(tipo)});
}

Posicion MundoMapa::asignar_cama_a(const std::string& duenio,ResultadoAccionCliente& resultado) {
    Posicion aparicion(0,0);

    // El jugador ya tenia una cama (retomó una partida guardada)
    for (const auto& [id, interactuable]: interactuables) {
        if (interactuable->obtener_punto_aparicion_de(duenio, aparicion)) {
            return aparicion;
        }
    }

    // Si no tiene busca la primera cama disponible
    for (const SpawnCama& spawn: mapa.get_spawns_camas()) {
        if (interactuable_en(spawn.zona) != nullptr) {
            continue;
        }
        aparicion = punto_aparicion_cama(spawn.zona);
        const uint32_t id_cama = crear_cama_en(spawn.zona, duenio, aparicion);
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
    std::vector<ObjetoAgregadoMensaje> objetos;

    for (const auto& [id, interactuable]: interactuables) {
        const Posicion& pos = interactuable->get_hitbox().get_posicion();
        objetos.push_back(ObjetoAgregadoMensaje{
                id, interactuable->get_tipo_para_cliente(), pos.get_x(), pos.get_y(),
                interactuable->get_estado(), interactuable->get_orientacion()});
    }

    for (const auto& [id, item]: items_en_suelo) {
        const Posicion& pos = item.hitbox.get_posicion();
        objetos.push_back(ObjetoAgregadoMensaje{id, item.tipo, pos.get_x(), pos.get_y(),
                                                estado_de_item(item.tipo)});
    }

    for (const auto& [id, decoracion]: decoraciones) {
        const Posicion& pos = decoracion.hitbox.get_posicion();
        objetos.push_back(ObjetoAgregadoMensaje{id, decoracion.tipo, pos.get_x(), pos.get_y(),
                                                EstadoObjeto::ETAPA_0});
    }
    return objetos;
}

const std::unordered_map<uint32_t, ItemDecoracion>& MundoMapa::get_decoraciones() const {
    return decoraciones;
}


std::vector<AvancePelea> MundoMapa::get_avances_pelea() {
    return combate.get_avances_pelea();
}
