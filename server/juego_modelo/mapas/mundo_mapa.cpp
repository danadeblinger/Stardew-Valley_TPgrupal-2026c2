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
#include "server/juego_modelo/interactuables/cama.h"
#include "server/juego_modelo/interactuables/cofre.h"
#include "server/juego_modelo/interactuables/cofre_mazmorra.h"
#include "server/juego_modelo/interactuables/cultivo.h"
#include "server/juego_modelo/interactuables/mineral.h"
#include "server/juego_modelo/interactuables/mueble_set.h"
#include "server/juego_modelo/interactuables/npc.h"
#include "server/juego_modelo/interactuables/trampa.h"

MundoMapa::MundoMapa(const Mapa& mapa, const std::string& nombre_mundo_mapa, const ConfiguracionJuego& config, const RegistroObjetos& registro):
        mapa(mapa),
        config(config),
        registro(registro),
        id_item(INICIO_ID_ITEM),
        id_npc(INICIO_ID_NPC),
        id_cultivo(INICIO_ID_CULTIVO),
        id_cofre(INICIO_ID_COFRE),
        id_enemigo(INICIO_ID_ENEMIGO),
        id_proyectil(1),
        id_trampa(INICIO_ID_TRAMPA),
        nombre(nombre_mundo_mapa),
        id_animal(INICIO_ID_ANIMAL),
        id_mineral(INICIO_ID_MINERAL),
        id_mueble_set(INICIO_ID_MUEBLE_SET),
        id_decoracion(INICIO_ID_DECORACION),
        id_cama(INICIO_ID_CAMA),
        nivel_actual(NIVEL_INICIAL_CAVERNA),
        habia_jugadores(false),
        subir_nivel_pendiente(false),  
        racha_esqueletos(0),
        ultima_sala_esqueleto(SIN_SALA_ESQUELETO),
        id_grupo_manada(INICIO_ID_GRUPO_MANADA),
        sala_con_calavera(false),
        danio_recibido_en_sala(false) {
          
    if (mapa.es_caverna()) {
        cargar_nivel();
    } else {
        instanciar(NivelGenerado{mapa.get_spawns_enemigos(), mapa.get_spawns_trampas(),
           mapa.get_spawns_cofres(), mapa.get_spawns_minerales()});
    }
    
    for (const SpawnNpc& spawn: mapa.get_spawns_npcs()) {
        crear_npc(spawn);
    }
    
    for (const SpawnSetComunitario& spawn: mapa.get_spawns_sets()) {
        crear_mueble_set(spawn);
    }

    for (const SpawnCama& spawn: mapa.get_spawns_camas()) {
        crear_cama(spawn);
    }
}

void MundoMapa::crear_enemigo(const SpawnEnemigo& spawn) {
    switch (spawn.tipo) {
        case TipoEnemigo::ESQUELETO:
            agregar_enemigo(std::make_unique<Esqueleto>(id_enemigo, spawn.posicion,
                                                        config.get_enemigos().esqueleto));
            break;
        case TipoEnemigo::ORCO:
            agregar_enemigo(std::make_unique<Orco>(id_enemigo, spawn.posicion,
                config.get_enemigos().orco, spawn.grupo));
            break;
        case TipoEnemigo::CALAVERA:
            agregar_enemigo(std::make_unique<Calavera>(id_enemigo, spawn.posicion, spawn.llama,
                                                       config.get_enemigos().calavera));
            break;
        case TipoEnemigo::VAMPIRO:
            crear_pareja_vampiros(spawn);
            break;
        default:
            throw std::invalid_argument("Tipo de enemigo no soportado en el mapa");
    }
}


// Intenta mover el enemigo y si no entra prueba solo en x y solo en y
// Si ninguno entra, el enemigo deja de caminar
void MundoMapa::mover_enemigo(Enemigo& enemigo, const Posicion& futura,
                              const Jugadores& jugadores) {
    const Posicion actual = enemigo.get_hitbox().get_posicion();
    const Posicion candidatas[] = {futura, Posicion(futura.get_x(), actual.get_y()),
                                   Posicion(actual.get_x(), futura.get_y())};
    for (const Posicion& candidata: candidatas) {
        Hitbox hitbox = enemigo.get_hitbox();
        hitbox.actualizar_posicion(candidata);
        if (enemigo_puede_ocupar(hitbox, enemigo, jugadores)) {
            enemigo.mover_a(candidata);
            return;
        }
    }
    enemigo.detener_movimiento();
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

bool MundoMapa::colisiona_con_enemigos(const Hitbox& hitbox,
                                       const Enemigo* enemigo_a_comparar) const {
    for (const auto& [id, enemigo]: enemigos) {
        if (enemigo.get() == enemigo_a_comparar || !enemigo->esta_vivo() ||
            enemigo->esta_esperando_revivir()) {
            continue;
        }
        
        if (hitbox.colisiona_con(enemigo->get_hitbox())) {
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
        if (jugador_a_comparar != nullptr && jugador_a_comparar->get_hitbox().colisiona_con(jugador.get_hitbox())) {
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
    return mapa.puede_ocupar(hitbox) && !colisiona_con_interactuables(hitbox) &&
           !colisiona_con_enemigos(hitbox, nullptr) &&
           !colisiona_con_jugadores(hitbox, &jugador, jugadores);
}

bool MundoMapa::enemigo_puede_ocupar(const Hitbox& hitbox, const Enemigo& enemigo,
                                     const Jugadores& jugadores) const {
    return mapa.puede_ocupar(hitbox) && !colisiona_con_interactuables(hitbox) &&
           !colisiona_con_enemigos(hitbox, &enemigo) &&
           !colisiona_con_jugadores(hitbox, nullptr, jugadores);
}

void MundoMapa::disparar(const Enemigo& origen, const Jugador& objetivo, float velocidad,
                         uint16_t danio, TipoLlama tipo) {
    const Posicion desde = origen.get_hitbox().get_centro();
    const Vector2D dir = desde.vector_hacia(objetivo.get_hitbox().get_centro());
    if (dir.x == 0 && dir.y == 0) {
        return;
    }

    const Hitbox hitbox(
            Posicion(desde.get_x() - TAMANIO_LLAMA / 2, desde.get_y() - TAMANIO_LLAMA / 2),
            TAMANIO_LLAMA, TAMANIO_LLAMA);

    proyectiles.emplace(id_proyectil, Proyectil{id_proyectil, tipo, dir, velocidad, danio,
                                                VIDA_LLAMA_SEGUNDOS, hitbox});
    id_proyectil++;
}
void MundoMapa::actualizar_proyectiles(float delta_time, Jugadores& jugadores,
                                       ResultadoAccionCliente& resultado) {
    for (auto it = proyectiles.begin(); it != proyectiles.end();) {
        Proyectil& proyectil = it->second;
        proyectil.tiempo_vida -= delta_time;

        const Posicion pos = proyectil.hitbox.get_posicion();
        proyectil.hitbox.actualizar_posicion(
                Posicion(pos.get_x() + proyectil.direccion.x * proyectil.velocidad * delta_time,
                         pos.get_y() + proyectil.direccion.y * proyectil.velocidad * delta_time));

        bool eliminar = proyectil.tiempo_vida <= 0 || !mapa.puede_ocupar(proyectil.hitbox);

        if (!eliminar) {
            for (auto& [id, jugador]: jugadores) {
                if (jugador.get_mapa() != nombre || jugador.esta_inconsciente()) {
                    continue;
                }
                if (proyectil.hitbox.colisiona_con(jugador.get_hitbox())) {
                    jugador.recibir_danio(proyectil.danio);
                    danio_recibido_en_sala = true;
                    enviar_accion(jugador.get_id(), AccionAnimada::RECIBIR_GOLPE,
                                  jugador.get_direccion(), resultado);
                    eliminar = true;
                    break;
                }
            }
        }

        if (eliminar) {
            it = proyectiles.erase(it);
        } else {
            ++it;
        }
    }
}

void MundoMapa::enviar_accion(uint32_t id_personaje, AccionAnimada accion, Direccion direccion,
                              ResultadoAccionCliente& resultado) {
    resultado.a_mapa(nombre,
                     AccionRealizadaMensaje{id_personaje, accion, direccion});
}

void MundoMapa::soltar_item(TipoObjeto tipo, uint8_t cantidad, const Posicion& pos,
                            ResultadoAccionCliente& resultado) {
    const Hitbox hitbox(pos, LADO_HITBOX_ITEM, LADO_HITBOX_ITEM);
    items_en_suelo.emplace(id_item, ItemSuelo{id_item, tipo, cantidad, hitbox});

    const EstadoObjeto estado = estado_de_item(tipo);
    resultado.a_mapa(nombre, ObjetoAgregadoMensaje{id_item, tipo, pos.get_x(), pos.get_y(), estado});
    id_item++;
}

void MundoMapa::actualizar(float delta_time, Jugadores& jugadores,
    ResultadoAccionCliente& resultado) {
    actualizar_jugadores(delta_time, jugadores);
    resolver_nivel_caverna(jugadores, resultado);
    actualizar_interactuables(delta_time, resultado);
    aplicar_danio_de_objetos(jugadores, resultado);
    notificar_sangre(jugadores);
    actualizar_enemigos(delta_time, jugadores, resultado);
    actualizar_proyectiles(delta_time, jugadores, resultado);
    eliminar_enemigos_muertos();
    procesar_recoleccion_items(jugadores, resultado);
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

std::vector<CambioPortalPendiente> MundoMapa::get_cambios_mapa() {
    std::vector<CambioPortalPendiente> t_pendientes = std::move(cambios_mapa_pendientes);
    cambios_mapa_pendientes.clear();
    return t_pendientes;
}

void MundoMapa::actualizar_interactuables(float delta_time, ResultadoAccionCliente& resultado) {
    for (auto& [id, interactuable]: interactuables) {
        interactuable->actualizar(delta_time, *this, resultado);
    }
}

void MundoMapa::actualizar_enemigos(float delta_time, Jugadores& jugadores,
                                    ResultadoAccionCliente& resultado) {
    for (auto& [id, enemigo]: enemigos) {
        bool esperaba_revivir = enemigo->esta_esperando_revivir();
        enemigo->actualizar_cooldown(delta_time);
        enemigo->actualizar(delta_time);

        if (esperaba_revivir && !enemigo->esta_esperando_revivir()) {
            enviar_accion(id, AccionAnimada::REVIVIR, enemigo->get_direccion(), resultado);
        }

        if (enemigo->debe_entregar_recompensa()) {
            const Posicion pos = enemigo->get_hitbox().get_posicion();
            if (enemigo->debe_droppear_oro()) {
                soltar_item(TipoObjeto::MONEDA_ORO, enemigo->sortear_oro(), pos, resultado);
            }
            if (enemigo->debe_droppear_plata()) {
                soltar_item(TipoObjeto::PLATA, 1, pos, resultado);
            }
            registrar_baja_para_set(*enemigo);
            enemigo->recompensa_ya_entregada();
        }

        if (!enemigo->esta_vivo() || enemigo->esta_esperando_revivir()) {
            continue;
        }

        Jugador* objetivo = elegir_objetivo(*enemigo, jugadores);
        if (objetivo) {
            enemigo->actualizar_objetivo(true, objetivo->get_hitbox().get_posicion());
        } else {
            enemigo->actualizar_objetivo(false, enemigo->get_hitbox().get_posicion());
        }

        mover_enemigo(*enemigo, enemigo->calcular_proxima_posicion(delta_time), jugadores);

        if (objetivo) {
            const std::optional<DisparoLlama> disparo = enemigo->debe_disparar();
            if (disparo) {
                enviar_accion(id, AccionAnimada::DISPARAR, enemigo->get_direccion(), resultado);
                disparar(*enemigo, *objetivo, disparo->velocidad, disparo->danio, disparo->tipo);
            } else {
                atacar_jugador(*enemigo, *objetivo, resultado);
            }
        }
    }
}

Jugador* MundoMapa::elegir_objetivo(const Enemigo& enemigo, Jugadores& jugadores) const {
    Jugador* elegido = nullptr;
    float menor_distancia = DISTANCIA_INICIAL_OBJETIVO;

    for (auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() != nombre || jugador.esta_inconsciente()) {
            continue;
        }
        if (!enemigo.ve_a(jugador.get_hitbox())) {
            continue;
        }
        const float distancia = enemigo.get_hitbox().distancia_a(jugador.get_hitbox());
        if (!elegido || distancia < menor_distancia) {
            elegido = &jugador;
            menor_distancia = distancia;
        }
    }
    return elegido;
}

void MundoMapa::atacar_jugador(Enemigo& enemigo, Jugador& objetivo, ResultadoAccionCliente& resultado) {
    if (!enemigo.atacar(objetivo)) {
        return;
    }
    danio_recibido_en_sala = true;
    enviar_accion(enemigo.get_id(), AccionAnimada::ATACAR, enemigo.get_direccion(), resultado);
    enviar_accion(objetivo.get_id(), AccionAnimada::RECIBIR_GOLPE, objetivo.get_direccion(), resultado);
}

void MundoMapa::notificar_sangre(const Jugadores& jugadores) {
    for (const auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() != nombre || !jugador.esta_grave()) {
            continue;
        }
        for (auto& [id_enemigo_actual, enemigo]: enemigos) {
            if (enemigo->get_tipo() == TipoEnemigo::VAMPIRO) {
                notificar_sangre_en_zona(jugador.get_hitbox(), *enemigo);
            }
        }
    }
}

void MundoMapa::notificar_sangre_en_zona(const Hitbox& pos_sangre, Enemigo& vampiro) {
    if (vampiro.esta_esperando_revivir() &&
        vampiro.get_hitbox().distancia_a(pos_sangre) <= RADIO_DETECCION_SANGRE) {
        vampiro.notificar_sangre_cercana();
    }
}

void MundoMapa::eliminar_enemigos_muertos() {
    for (auto it = enemigos.begin(); it != enemigos.end();) {
        if (it->second->debe_ser_eliminado()) {
            it = enemigos.erase(it);
        } else {
            ++it;
        }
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

bool MundoMapa::atacar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    for (auto& [id, enemigo]: enemigos) {
        if (!enemigo->es_atacable() || !enemigo->get_hitbox().colisiona_con(zona)) {
            continue;
        }
        enemigo->recibir_danio(jugador.get_danio());
        const bool cayo = enemigo->esta_caido();
        const AccionAnimada accion = cayo ? AccionAnimada::MORIR : AccionAnimada::RECIBIR_GOLPE;
        enviar_accion(id, accion, enemigo->get_direccion(), resultado);
        if (cayo) {
            avisar_muerte_a_pareja(*enemigo);
        }
        return true;
    }
    return false;
}

bool MundoMapa::regar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    Interactuable* objeto = interactuable_en(zona);
    if (!objeto) {
        return false;
    }
    return objeto->regar(jugador, resultado);
}

bool MundoMapa::picar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    Interactuable* objeto = interactuable_en(zona);
    if (!objeto || !objeto->picar(jugador, resultado)) {
        return false;
    }
    if (objeto->debe_ser_eliminado()) {
    entregar_mineral(*objeto, jugador, resultado);
    limpiar_eliminados(resultado); // se destruye la roca
    }
    return true;
}

bool MundoMapa::cavar_en(const Hitbox& zona, Jugador& jugador, ResultadoAccionCliente& resultado) {
    if (!mapa.es_granja()) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR",
                                                          "Solo puedes cavar en la granja."});
        return false;
    }
    const Posicion& posicion = zona.get_posicion();
    uint16_t tile_x = static_cast<uint16_t>(posicion.get_x()) / TAMANIO_TILE;
    uint16_t tile_y = static_cast<uint16_t>(posicion.get_y()) / TAMANIO_TILE;

    if (!mapa.tile_esta_dentro_de_los_limites(tile_x, tile_y)) {
        return false;
    }

    const Tile& tile = mapa.get_tile(tile_x, tile_y);

    // Si es cero, no se puede cavar
    if (tile.tile_al_cavar == 0) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", "Este suelo no se puede cavar."});
        return false;
    }

    if (colisiona_con_interactuables(zona)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::ERROR, "ERROR", "No se puede cavar."});
        return false;
    }

    uint32_t nuevo_id_suelo_d = tile.tile_al_cavar;

    mapa.establecer_suelo(tile_x, tile_y, nuevo_id_suelo_d, true);

    resultado.a_mapa(nombre, TerrenoActualizadoMensaje{nuevo_id_suelo_d, tile_x, tile_y});
    return true;
}
std::optional<DatosCultivo> MundoMapa::datos_cultivo(TipoObjeto semilla) const {
    switch (semilla) {
        case TipoObjeto::SEMILLA_FRUTILLA:
            return DatosCultivo{TipoObjeto::FRUTILLA, FRUTILLA_DIAS, FRUTILLA_RIEGOS, false, true, FRUTILLA_DIAS_RECOSECHA};
        case TipoObjeto::SEMILLA_CEBOLLA_VERDEO:
            return DatosCultivo{TipoObjeto::CEBOLLA_VERDEO, CEBOLLA_DIAS, CEBOLLA_RIEGOS, false, false, 0};
        case TipoObjeto::SEMILLA_PAPA:
            return DatosCultivo{TipoObjeto::PAPA, PAPA_DIAS, PAPA_RIEGOS, true, false, 0};
        case TipoObjeto::SEMILLA_CALABAZA:
            return DatosCultivo{TipoObjeto::CALABAZA, CALABAZA_DIAS, CALABAZA_RIEGOS, false, false, 0};
        default:
        return std::nullopt;
    }
}

bool MundoMapa::crear_cultivo(Jugador& jugador, uint8_t casillero, const Hitbox& zona, const DatosCultivo& datos, ResultadoAccionCliente& resultado) {
    auto cultivo = std::make_unique<Cultivo>(id_cultivo, zona, datos.fruto, datos.dias_crecimiento, datos.riegos_requeridos, datos.tolera_riego, datos.recosechable, datos.dias_recosecha);
    if (!jugador.retirar_objeto(casillero, 1)) {
        return false;
    }
    interactuables.emplace(id_cultivo, std::move(cultivo));
    resultado.a_jugador(jugador.get_id(), InventarioActualizadoMensaje{jugador.get_inventario_dto()});
    resultado.a_mapa(nombre, ObjetoAgregadoMensaje{id_cultivo, datos.fruto, zona.get_posicion().get_x(), zona.get_posicion().get_y(), EstadoObjeto::ETAPA_0});
    ++id_cultivo;
    return true;
}

bool MundoMapa::plantar_en(Jugador& jugador, uint8_t casillero, TipoObjeto semilla, uint16_t tile_x, uint16_t tile_y, ResultadoAccionCliente& resultado) {
    // Los cultivos solamente se pueden plantar en la granja.
    if (!mapa.es_granja()) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "Solo puedes plantar en la granja."});
        return false;
    }
    // Validar que el tile exista.
    if (!mapa.tile_esta_dentro_de_los_limites(tile_x, tile_y)) {
        return false;
    }
    // Validar que el terreno este preparado para plantar.
    const Tile& tile = mapa.get_tile(tile_x, tile_y);
    if (!tile.plantable) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "Primero tienes que preparar el terreno con la pala."});
        return false;
    }
    // Construir la hitbox del terreno elegido.
    const Hitbox zona(Posicion(tile_x * TAMANIO_TILE, tile_y * TAMANIO_TILE), TAMANIO_TILE, TAMANIO_TILE);
    // Validar distancia.
    if (!jugador.esta_al_alcance(zona)) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "Estas demasiado lejos para plantar."});
        return false;
    }
    // Evitar plantar dos cultivos en el mismo tile.
    if (interactuable_en(zona) != nullptr) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "Ya hay algo plantado en este lugar."});
        return false;
    }
    const std::optional<DatosCultivo> datos = datos_cultivo(semilla);
    if (!datos.has_value()) {
        return false;
    }
    return crear_cultivo(jugador, casillero, zona, *datos, resultado);
}

bool MundoMapa::es_cuadro(TipoObjeto tipo) const {
    return tipo == TipoObjeto::DECO_CUADRO_1 || tipo == TipoObjeto::DECO_CUADRO_2 || tipo == TipoObjeto::DECO_CUADRO_3 || tipo == TipoObjeto::DECO_CUADRO_CALAMAR;
}

bool MundoMapa::hay_objetos_en_lugar(const Hitbox& zona) {
    if (interactuable_en(zona) != nullptr) {
        return true;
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

bool MundoMapa::ubicacion_valida(TipoObjeto tipo, uint16_t tile_x, uint16_t tile_y, const Hitbox& zona) {
    if (!mapa.tile_esta_dentro_de_los_limites(tile_x, tile_y)) {
        return false;
    }
    const Tile& tile = mapa.get_tile(tile_x, tile_y);
    const bool cuadro = es_cuadro(tipo);
    const bool pared = tile.id_suelo >= 186 && tile.id_suelo <= 246;
    if (cuadro) {
        return pared;
    }
    return !tile.colision && !pared && !hay_objetos_en_lugar(zona);
}

bool MundoMapa::colocar_decoracion(Jugador& jugador, uint8_t casillero, TipoObjeto tipo, uint16_t tile_x, uint16_t tile_y, ResultadoAccionCliente& resultado) {    
    if (!mapa.es_interior_cabana()) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", MSG_DECORAR_SOLO_CABANA});
        return false;
    }
    const Hitbox zona(Posicion(tile_x * TAMANIO_TILE, tile_y * TAMANIO_TILE), TAMANIO_TILE, TAMANIO_TILE);

    if (!ubicacion_valida(tipo, tile_x, tile_y, zona)) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "No podes colocar esa decoracion en ese lugar."});
        return false;
    }
    if (!jugador.esta_al_alcance(zona)) {
        return false;
    }
    if (hay_objetos_en_lugar(zona)) {
        resultado.a_jugador(jugador.get_id(), MensajeChat{TipoChat::ERROR, "ERROR", "Ya hay un objeto en ese lugar."});
        return false;
    }
    if (!jugador.retirar_objeto(casillero, 1)) {
        return false;
    }
    const uint32_t id = id_decoracion++;
    decoraciones.emplace(id, ItemDecoracion{id, tipo, zona});
    resultado.a_jugador(jugador.get_id(), InventarioActualizadoMensaje{jugador.get_inventario_dto()});
    const Posicion& posicion = zona.get_posicion();
    resultado.a_mapa(nombre, ObjetoAgregadoMensaje{id, tipo, posicion.get_x(), posicion.get_y(), EstadoObjeto::ETAPA_0});

    return true;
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

Interactuable* MundoMapa::interactuable_en(const Hitbox& zona) {
    for (auto& [id, interactuable]: interactuables) {
        if (interactuable->get_hitbox().colisiona_con(zona)) {
            return interactuable.get();
        }
    }
    return nullptr;
}

bool MundoMapa::animal_puede_ocupar(const Hitbox& hitbox_animal, uint32_t id_animal) const {
    return mapa.puede_ocupar(hitbox_animal) && !colisiona_con_interactuables(hitbox_animal, id_animal) &&
           !colisiona_con_enemigos(hitbox_animal, nullptr);
}
Interactuable* MundoMapa::get_interactuable_por_id(uint32_t id) {
    auto it = interactuables.find(id);
    if (it != interactuables.end()) {
        return it->second.get();
    }
    return nullptr;
}

void MundoMapa::procesar_fin_de_dia(ResultadoAccionCliente& resultado) {
    for (auto& [id, interactuable]: interactuables) {
        interactuable->al_terminar_dia(resultado);
    }
    limpiar_eliminados(resultado);
}

const std::string& MundoMapa::get_nombre() const { return nombre; }

const Mapa& MundoMapa::get_mapa() const { return mapa; }

std::vector<EnemigoDTO> MundoMapa::get_enemigos_dto() const {
    std::vector<EnemigoDTO> dtos;
    dtos.reserve(enemigos.size());
    for (const auto& [id, enemigo]: enemigos) {
        dtos.push_back(enemigo->get_dto());
    }
    return dtos;
}

std::vector<ProyectilDTO> MundoMapa::get_proyectiles_dto() const {
    std::vector<ProyectilDTO> dtos;
    dtos.reserve(proyectiles.size());
    for (const auto& [id, proyectil]: proyectiles) {
        const Posicion& pos = proyectil.hitbox.get_posicion();
        dtos.push_back(ProyectilDTO{id, proyectil.tipo, pos.get_x(), pos.get_y()});
    }
    return dtos;
}

std::vector<AnimalDTO> MundoMapa::get_animales_dto() const {
    std::vector<AnimalDTO> dtos;
    for (const auto& [id, interactuable]: interactuables) {
        const std::optional<AnimalDTO> animal = interactuable->get_animal_dto();
        if (animal) {
            dtos.push_back(*animal);
        }
    }
    return dtos;
}

void MundoMapa::agregar_enemigo(std::unique_ptr<Enemigo> enemigo) {
    if (!mapa.puede_ocupar(enemigo->get_hitbox()) ||
        colisiona_con_enemigos(enemigo->get_hitbox(), nullptr)) {
        throw std::invalid_argument(
                "Mapa '" + nombre +
                "': un enemigo se superpone con un obstaculo, una pared u otro enemigo");
    }
    enemigos.emplace(id_enemigo, std::move(enemigo));
    ++id_enemigo;
}

// Los ids de la pareja son consecutivos y cada uno guarda el del otro
void MundoMapa::crear_pareja_vampiros(const SpawnEnemigo& spawn) {
    if (!spawn.posicion_pareja) {
        throw std::invalid_argument("Mapa '" + nombre +
                                    "': un vampiro necesita la posicion de su pareja");
    }
    const uint32_t id_vampira = id_enemigo;
    const uint32_t id_vampiro = id_enemigo + 1;

    agregar_enemigo(std::make_unique<Vampiro>(id_vampira, GeneroVampiro::VAMPIRA, spawn.posicion,
                                              id_vampiro, config.get_enemigos().vampira));

    agregar_enemigo(std::make_unique<Vampiro>(id_vampiro, GeneroVampiro::VAMPIRO,
                                              *spawn.posicion_pareja, id_vampira,
                                              config.get_enemigos().vampiro));
}

void MundoMapa::avisar_muerte_a_pareja(const Enemigo& caido) {
    const std::optional<uint32_t> id_pareja = caido.get_id_pareja();
    if (!id_pareja) {
        return;
    }
    const auto it = enemigos.find(*id_pareja);
    if (it != enemigos.end() && !it->second->esta_caido()) {
        it->second->notificar_muerte_aliado();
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

void MundoMapa::crear_trampa(const SpawnTrampa& spawn) {
    const ConfigTrampas& cfg = config.get_trampas();
    const ConfigTrampa& cfg_trampa =
            (spawn.tipo == TipoObjeto::TRAMPA_PINCHES) ? cfg.pinches : cfg.lanzallamas;
    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    interactuables.emplace(id_trampa,
                           std::make_unique<Trampa>(id_trampa, spawn.tipo, hitbox, cfg_trampa, spawn.orientacion));
    ++id_trampa;
}

void MundoMapa::crear_cofre_mazmorra(const SpawnCofre& spawn) {
    const ConfigCofres& cfg = config.get_cofres();
    const uint32_t oro = static_cast<uint32_t>(
            rng.obtener_entre(static_cast<int>(cfg.oro_minimo), static_cast<int>(cfg.oro_maximo)));
    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    interactuables.emplace(id_cofre, std::make_unique<CofreMazmorra>(id_cofre, hitbox, oro));
    ++id_cofre;
}

std::vector<ObjetoAgregadoMensaje> MundoMapa::get_objetos_agregados() const {
    std::vector<ObjetoAgregadoMensaje> objetos;
 
    for (const auto& [id, interactuable]: interactuables) {
        const Posicion& pos = interactuable->get_hitbox().get_posicion();
        objetos.push_back(ObjetoAgregadoMensaje{id, interactuable->get_tipo_para_cliente(),
        pos.get_x(), pos.get_y(),
        interactuable->get_estado(), 
        interactuable->get_orientacion()});
    }
 
    for (const auto& [id, item]: items_en_suelo) {
        const Posicion& pos = item.hitbox.get_posicion();
        objetos.push_back(
        ObjetoAgregadoMensaje{id, item.tipo, pos.get_x(), pos.get_y(), estado_de_item(item.tipo)});
    }

    for (const auto& [id, decoracion]: decoraciones) {
    const Posicion& pos = decoracion.hitbox.get_posicion();
    objetos.push_back(ObjetoAgregadoMensaje{id, decoracion.tipo, pos.get_x(), pos.get_y(), EstadoObjeto::ETAPA_0});
    }
    return objetos;
}

Hitbox MundoMapa::zona_de_tile(uint16_t x_tile, uint16_t y_tile) const {
    return Hitbox(Posicion(x_tile * TAMANIO_TILE, y_tile * TAMANIO_TILE), TAMANIO_TILE,TAMANIO_TILE);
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

void MundoMapa::crear_npc(const SpawnNpc& spawn) {
    const Posicion pies(spawn.posicion.get_x() + (TAMANIO_TILE - NPC_ANCHO_HITBOX) / 2,
        spawn.posicion.get_y() + TAMANIO_TILE - NPC_ALTO_HITBOX);
    const Hitbox hitbox(pies, NPC_ANCHO_HITBOX, NPC_ALTO_HITBOX);
    interactuables.emplace(id_npc, armar_npc(id_npc, spawn.tipo, hitbox));
    ++id_npc;
}

void MundoMapa::crear_cama(const SpawnCama& spawn) {
    interactuables.emplace(id_cama, std::make_unique<Cama>(id_cama, spawn.zona));
    ++id_cama;
}

std::vector<TipoObjeto> MundoMapa::ids_de(CategoriaObjeto categoria) const {
    std::vector<TipoObjeto> ids;
    for (const InfoObjeto* info: registro.de_categoria(categoria)) {
        ids.push_back(info->id);
    }
    return ids;
}

uint8_t MundoMapa::contar_animales(TipoObjeto especie) const {
    uint8_t cantidad = 0;
    for (const auto& par : interactuables) {
        const auto& interactuable = par.second;
        if (interactuable->get_tipo() == TipoInteractuable::ANIMAL && interactuable->get_subtipo() == especie) {
            ++cantidad;
        }
    }
    return cantidad;
}

bool MundoMapa::puede_agregar_animales(TipoObjeto especie, uint8_t cantidad) const {
    if (especie == TipoObjeto::VACA) {
        return contar_animales(especie) + cantidad <= MAX_VACAS_POR_GRANJA;
    }
    if (especie == TipoObjeto::GALLINA) {
        return contar_animales(especie) + cantidad <= MAX_GALLINAS_POR_GRANJA;
    }
    return false;
}

// Que vende y que compra cada comerciante MODULARIZAR
std::unique_ptr<Interactuable> MundoMapa::armar_npc(uint32_t id, TipoObjeto tipo,
    const Hitbox& hitbox) const {
    switch (tipo) {
        case TipoObjeto::NPC_MARNIE:
            return std::make_unique<Npc>(id, tipo, hitbox, registro, "Marnie",
                "Hola! Soy Marnie, la ganadera del pueblo.",
                ids_de(CategoriaObjeto::ANIMAL),
                std::vector<CategoriaObjeto>{CategoriaObjeto::ANIMAL});
        case TipoObjeto::NPC_CLINT:
            return std::make_unique<Npc>(id, tipo, hitbox, registro, "Clint",
            "Soy Clint, el herrero. Compro todos tus minerales.",
            std::vector<TipoObjeto>{},
            std::vector<CategoriaObjeto>{CategoriaObjeto::MINERAL});
        case TipoObjeto::NPC_PIERRE:
            return std::make_unique<Npc>(
                id, tipo, hitbox, registro, "Pierre",
                "Bienvenido a Pierre's General Store. Semillas y cosechas.",
                ids_de(CategoriaObjeto::SEMILLA),
                std::vector<CategoriaObjeto>{CategoriaObjeto::PRODUCTO_GRANJA});
        case TipoObjeto::NPC_ROBIN: {
            std::vector<TipoObjeto> catalogo = ids_de(CategoriaObjeto::DECORATIVO);
            return std::make_unique<Npc>(id, tipo, hitbox, registro, "Robin",
                "Hola, soy Robin, la carpintera. Mirá mi catálogo.",
                catalogo, std::vector<CategoriaObjeto>{});
        }
        default:
            throw std::invalid_argument("Tipo de npc desconocido");
    }
}

bool MundoMapa::esta_en_sector_animal(
    const Hitbox& hitbox, TipoObjeto especie) const {
    const Posicion& posicion = hitbox.get_posicion();
    float x_min;
    float x_max;

    if (especie == TipoObjeto::GALLINA) {
        x_min = 3 * TAMANIO_TILE;
        x_max = 14 * TAMANIO_TILE;    
    } else {
        x_min = 17 * TAMANIO_TILE;
        x_max = 34 * TAMANIO_TILE;
    }

    const float y_min = 32 * TAMANIO_TILE;
    const float y_max = 42 * TAMANIO_TILE;
    return posicion.get_x() >= x_min && posicion.get_y() >= y_min && posicion.get_x() + hitbox.get_ancho() <= x_max &&
           posicion.get_y() + hitbox.get_alto() <= y_max;
}

std::optional<Posicion> MundoMapa::buscar_posicion_animal(TipoObjeto especie) const {
    uint16_t x_inicial;
    uint16_t x_final;
    if (especie == TipoObjeto::GALLINA) {
        x_inicial = 3;
        x_final = 14;
    } else {
        x_inicial = 17;
        x_final = 34;
    }

    for (uint16_t y = 39; y < 43; ++y) {
        for (uint16_t x = x_inicial; x < x_final; ++x) {
            const Posicion posicion(x * TAMANIO_TILE, y * TAMANIO_TILE);
            const Hitbox hitbox(posicion, TAMANIO_TILE, TAMANIO_TILE);
            if (!mapa.puede_ocupar(hitbox) || colisiona_con_interactuables(hitbox)) {
                continue;
            }
            return posicion;
        }
    }
    return std::nullopt;
}


bool MundoMapa::agregar_animal(TipoObjeto especie, uint8_t cantidad) {
    if (!mapa.es_granja() || cantidad == 0 || !puede_agregar_animales(especie, cantidad)) {
        return false;
    }
    std::vector<uint32_t> ids_creados;
    for (uint8_t i = 0; i < cantidad; ++i) {
        const auto posicion = buscar_posicion_animal(especie);
        if (!posicion.has_value()) {
            for (uint32_t id : ids_creados) {
                interactuables.erase(id);
            }
            return false;
        }
        const float tamanio = static_cast<float>(TAMANIO_TILE);
        const Hitbox hitbox(posicion.value(), tamanio, tamanio);
        interactuables.emplace(id_animal, std::make_unique<Animal>(id_animal, especie, hitbox));
        ids_creados.push_back(id_animal);
        ++id_animal;
    }
    return true;
}


bool MundoMapa::vender_animales(TipoObjeto especie, uint8_t cantidad, ResultadoAccionCliente& resultado) {
    if (!mapa.es_granja() || cantidad == 0 || contar_animales(especie) < cantidad) {
        return false;
    }
    uint8_t restantes = cantidad;
    for (auto it = interactuables.begin(); it != interactuables.end() && restantes > 0;) {
        Interactuable* interactuable = it->second.get();
        if (interactuable->get_tipo() == TipoInteractuable::ANIMAL && interactuable->get_subtipo() == especie) {
            resultado.a_mapa(nombre, ObjetoEliminadoMensaje{interactuable->get_id()});
            it = interactuables.erase(it);
            --restantes;
        } else {
            ++it;
        }
    }
    return restantes == 0;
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
        invocar_manada_orcos(jugador.get_hitbox(), resultado);
    }
}

void MundoMapa::invocar_manada_orcos(const Hitbox& cerca_de, ResultadoAccionCliente& resultado) {
    const int cantidad = rng.obtener_entre(ORCOS_POR_GRUPO_MIN, ORCOS_POR_GRUPO_MAX);
    const Posicion centro = cerca_de.get_posicion();
    int invocados = 0;
    const uint32_t id_grupo = ++id_grupo_manada;
    
    for (std::size_t i = 0; i < VECINOS_GRUPO.size() && invocados < cantidad; ++i) {
        const Posicion candidata(centro.get_x() + VECINOS_GRUPO[i].first * DISTANCIA_MANADA,
        centro.get_y() + VECINOS_GRUPO[i].second * DISTANCIA_MANADA);
    
        if (intentar_agregar_orco(candidata, id_grupo)) {
            ++invocados;
        }
    }
    
    resultado.a_mapa(nombre,
    MensajeChat{TipoChat::SISTEMA, EMISOR_MINA, MSG_MANADA_ORCOS});
}

bool MundoMapa::intentar_agregar_orco(const Posicion& posicion, uint32_t id_grupo) {
    const Hitbox hitbox(posicion, ANCHO_HITBOX_ORCO, ALTO_HITBOX_ORCO);
    
    if (!mapa.puede_ocupar(hitbox) || colisiona_con_interactuables(hitbox) ||
        colisiona_con_enemigos(hitbox, nullptr)) {
        return false;
    }
    
    agregar_enemigo(std::make_unique<Orco>(id_enemigo, posicion, config.get_enemigos().orco, id_grupo));
    return true;
}

void MundoMapa::crear_mineral(const SpawnMineral& spawn) {
    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    interactuables.emplace(id_mineral, std::make_unique<Mineral>(id_mineral, hitbox, spawn.tipo));
    ++id_mineral;
}

EstadoObjeto MundoMapa::estado_de_item(TipoObjeto tipo) const {
    return (tipo == TipoObjeto::MONEDA_ORO) ? EstadoObjeto::ETAPA_0 : EstadoObjeto::ETAPA_3;
}

void MundoMapa::instanciar(const NivelGenerado& nivel) {
    for (const SpawnEnemigo& spawn: nivel.enemigos) {
        crear_enemigo(spawn);
    }
    for (const SpawnTrampa& spawn: nivel.trampas) {
        crear_trampa(spawn);
    }
    for (const SpawnCofre& spawn: nivel.cofres) {
        crear_cofre_mazmorra(spawn);
    }
    for (const SpawnMineral& spawn: nivel.minerales) {
        crear_mineral(spawn);
    }
}

void MundoMapa::vaciar_nivel() {
    enemigos.clear();
    proyectiles.clear();
    items_en_suelo.clear();
    interactuables.clear();
}

void MundoMapa::cargar_nivel() {
    vaciar_nivel();
    GeneradorNivel generador(mapa);
    instanciar(generador.generar(nivel_actual));
    sala_con_calavera = hay_enemigo_de_tipo(TipoEnemigo::CALAVERA);
    danio_recibido_en_sala = false;
}

void MundoMapa::reiniciar_caverna() {
    nivel_actual = NIVEL_INICIAL_CAVERNA;
    reiniciar_seguimiento_pelea();
    cargar_nivel();
}

bool MundoMapa::hay_jugadores_en_mapa(const Jugadores& jugadores) const {
    return std::any_of(jugadores.begin(), jugadores.end(), [this](const auto& entrada) {
        return entrada.second.get_mapa() == nombre;
    });
}

void MundoMapa::presentar_a(uint32_t id_jugador, const Posicion& llegada,
    ResultadoAccionCliente& resultado) const {
    resultado.a_jugador(id_jugador,
    CambioMapaMensaje{mapa.get_dto(), llegada.get_x(), llegada.get_y()});
    for (const ObjetoAgregadoMensaje& objeto: get_objetos_agregados()) {
        resultado.a_jugador(id_jugador, objeto);
    }
}

// sube el nivel de todos los que estan en la caverna y los vuelve a poner en la entrada
void MundoMapa::subir_nivel(Jugadores& jugadores, ResultadoAccionCliente& resultado) {
    registrar_sala_sin_danio();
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

// cheat
bool MundoMapa::pasar_de_nivel() {
    if (!mapa.es_caverna() || nivel_actual >= NIVELES_CAVERNA) {
        return false;
    }
    subir_nivel_pendiente = true;
    return true;
}

void MundoMapa::cuidar_todos(TipoInteractuable tipo, Jugador& jugador, ResultadoAccionCliente& resultado) {
    for (auto& [id, interactuable]: interactuables) {
        if (interactuable->get_tipo() == tipo) {
            interactuable->cuidar(jugador, resultado);
        }
    }
}

void MundoMapa::crear_mueble_set(const SpawnSetComunitario& spawn) {
    interactuables.emplace(id_mueble_set,
        std::make_unique<MuebleSet>(id_mueble_set, spawn.id_set, spawn.zona));
    ++id_mueble_set;
}

void MundoMapa::registrar_baja_para_set(const Enemigo& enemigo) {
    switch (enemigo.get_tipo()) {
        case TipoEnemigo::ESQUELETO:
            registrar_esqueleto_caido();
            break;
        case TipoEnemigo::VAMPIRO:
            registrar_vampiro_caido(enemigo);
            break;
        case TipoEnemigo::ORCO:
            registrar_orco_caido(enemigo);
            break;
        default:
            break; 
    }
}

void MundoMapa::registrar_esqueleto_caido() {
    if (nivel_actual == ultima_sala_esqueleto) {
        return;  // otro de la misma sala no suma
    }

    const bool es_consecutiva = ultima_sala_esqueleto != SIN_SALA_ESQUELETO && nivel_actual == ultima_sala_esqueleto + 1;

    racha_esqueletos = es_consecutiva ? racha_esqueletos + 1 : 1;
    ultima_sala_esqueleto = nivel_actual;
    avances_pelea_pendientes.push_back(AvancePelea{INDICE_REQ_PELEA_ESQUELETOS, racha_esqueletos});
}

// Vampiros distintos de la misma pareja
void MundoMapa::registrar_vampiro_caido(const Enemigo& vampiro) {
    const std::optional<uint32_t> id_pareja = vampiro.get_id_pareja();

    if (!id_pareja) {
        return;
    }

    std::set<uint32_t>& caidos = vampiros_caidos_por_pareja[std::min(vampiro.get_id(), *id_pareja)];
    caidos.insert(vampiro.get_id());
    avances_pelea_pendientes.push_back(
        AvancePelea{INDICE_REQ_PELEA_VAMPIROS, static_cast<uint32_t>(caidos.size())});
}

// Orcos del mismo grupo
void MundoMapa::registrar_orco_caido(const Enemigo& orco) {
    const std::optional<uint32_t> grupo = orco.get_id_grupo();

    if (!grupo) {
        return;
    }

    avances_pelea_pendientes.push_back(
        AvancePelea{INDICE_REQ_PELEA_ORCOS, ++orcos_caidos_por_grupo[*grupo]});
}

// Se llama al dejar una sala por la escalera
void MundoMapa::registrar_sala_sin_danio() {
    if (sala_con_calavera && !danio_recibido_en_sala) {
        avances_pelea_pendientes.push_back(
            AvancePelea{INDICE_REQ_PELEA_CALAVERAS, PELEA_CALAVERAS_REQUERIDAS});
    }
}

void MundoMapa::reiniciar_seguimiento_pelea() {
    racha_esqueletos = 0;
    ultima_sala_esqueleto = SIN_SALA_ESQUELETO;
    orcos_caidos_por_grupo.clear();
    vampiros_caidos_por_pareja.clear();
}

bool MundoMapa::hay_enemigo_de_tipo(TipoEnemigo tipo) const {
    return std::any_of(enemigos.begin(), enemigos.end(),
        [tipo](const auto& entrada) { 
            return entrada.second->get_tipo() == tipo; }
        );
}

std::vector<AvancePelea> MundoMapa::get_avances_pelea() {
    std::vector<AvancePelea> pendientes = std::move(avances_pelea_pendientes);
    avances_pelea_pendientes.clear();
    return pendientes;
}
