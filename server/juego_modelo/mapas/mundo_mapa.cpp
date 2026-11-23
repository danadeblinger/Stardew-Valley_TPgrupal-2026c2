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
#include "server/juego_modelo/enemigos/calavera.h"
#include "server/juego_modelo/enemigos/esqueleto.h"
#include "server/juego_modelo/enemigos/orco.h"
#include "server/juego_modelo/enemigos/vampiro.h"
#include "server/juego_modelo/interactuables/animal.h"
#include "server/juego_modelo/interactuables/cofre.h"
#include "server/juego_modelo/interactuables/cofre_mazmorra.h"
#include "server/juego_modelo/interactuables/cultivo.h"
#include "server/juego_modelo/interactuables/mineral.h"
#include "server/juego_modelo/interactuables/mueble_set.h"
#include "server/juego_modelo/interactuables/npc.h"
#include "server/juego_modelo/interactuables/trampa.h"

MundoMapa::MundoMapa(const Mapa& mapa, const std::string& nombre_mundo_mapa,
                     const ConfiguracionJuego& config, const RegistroObjetos& registro):
        mapa(mapa),
        config(config),
        registro(registro),
        nombre(nombre_mundo_mapa),
        rng(),
        id_item(INICIO_ID_ITEM),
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

        if (!jugador_puede_ocupar(hitbox_futura, jugador, jugadores)) {
            continue;
        }

        jugador.mover_a(posicion_futura);
        const Portal* portal = mapa.portal_en(hitbox_futura);

        if (portal != nullptr) {
            registrar_portal(*portal, jugador);
        }
    }
}

void MundoMapa::actualizar_interactuables(float delta_time, ResultadoAccionCliente& resultado) {
    for (auto& [id, interactuable]: interactuables) {
        interactuable->actualizar(delta_time, *this, resultado);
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

bool MundoMapa::jugador_puede_ocupar(const Hitbox& hitbox, const Jugador& jugador,
                                     const Jugadores& jugadores) const {
    return es_zona_libre_de_obstaculos(hitbox) &&
           !colisiona_con_jugadores(hitbox, &jugador, jugadores);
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

// ======== METODOS PUBLICOS ==================

void MundoMapa::actualizar(float delta_time, Jugadores& jugadores,
                           ResultadoAccionCliente& resultado) {
    actualizar_jugadores(delta_time, jugadores);
    resolver_nivel_caverna(jugadores, resultado);
    actualizar_interactuables(delta_time, resultado);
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

void MundoMapa::interactuar_con(Jugador& jugador, uint16_t x_tile, uint16_t y_tile,
                                ResultadoAccionCliente& resultado) {
    const Hitbox zona(Posicion(x_tile * TAMANIO_TILE, y_tile * TAMANIO_TILE), TAMANIO_TILE,
                      TAMANIO_TILE);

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
    const Hitbox zona(Posicion(x_tile * TAMANIO_TILE, y_tile * TAMANIO_TILE), TAMANIO_TILE,
                      TAMANIO_TILE);
    return interactuable_en(zona);
}

bool MundoMapa::es_zona_libre_de_obstaculos(const Hitbox& hitbox) const {
    return mapa.puede_ocupar(hitbox) && !colisiona_con_interactuables(hitbox);
}

void MundoMapa::establecer_suelo_tile(uint16_t tile_x, uint16_t tile_y, uint32_t nuevo_id_suelo,
                                      bool es_plantable) {
    mapa.establecer_suelo(tile_x, tile_y, nuevo_id_suelo, es_plantable);
}

bool MundoMapa::animal_puede_ocupar(const Hitbox& hitbox_animal, uint32_t id_animal_actual) const {
    return granja.animal_puede_ocupar(hitbox_animal, id_animal_actual);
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

void MundoMapa::procesar_fin_de_dia(ResultadoAccionCliente& resultado) {
    for (auto& [id, interactuable]: interactuables) {
        interactuable->al_terminar_dia(resultado);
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
        objetos.push_back(ObjetoAgregadoMensaje{id, interactuable->get_tipo_para_cliente(),
                                                pos.get_x(), pos.get_y(),
                                                interactuable->get_estado()});
    }

    for (const auto& [id, item]: items_en_suelo) {
        const Posicion& pos = item.hitbox.get_posicion();
        objetos.push_back(ObjetoAgregadoMensaje{id, item.tipo, pos.get_x(), pos.get_y(),
                                                estado_de_item(item.tipo)});
    }
    return objetos;
}

std::vector<AvancePelea> MundoMapa::get_avances_pelea() {
    return combate.get_avances_pelea();
}
