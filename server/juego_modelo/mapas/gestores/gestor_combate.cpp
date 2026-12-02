#include "gestor_combate.h"

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <utility>

#include "server/juego_modelo/entidades/enemigos/calavera.h"
#include "server/juego_modelo/entidades/enemigos/esqueleto.h"
#include "server/juego_modelo/entidades/enemigos/orco.h"
#include "server/juego_modelo/entidades/enemigos/vampiro.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/gestores/colisiones_mapa.h"
#include "server/juego_modelo/mapas/gestores/gestor_items_suelo.h"

GestorCombate::GestorCombate(const Mapa& mapa, const std::string& nombre_mapa,
                             const ColisionesMapa& colisiones, GestorItemsSuelo& items_suelo,
                             const ConfiguracionJuego& config, RNG& rng):
        mapa(mapa),
        nombre_mapa(nombre_mapa),
        colisiones(colisiones),
        items_suelo(items_suelo),
        config(config),
        rng(rng),
        id_enemigo(INICIO_ID_ENEMIGO),
        id_proyectil(1),
        id_grupo_manada(INICIO_ID_GRUPO_MANADA) {}

void GestorCombate::limpiar() {
    enemigos.clear();
    proyectiles.clear();
}

void GestorCombate::cargar_nivel() {
    seguimiento.al_cargar_nivel(hay_enemigo_de_tipo(TipoEnemigo::CALAVERA));
}

void GestorCombate::reiniciar_caverna() { seguimiento.al_reiniciar_caverna(); }

void GestorCombate::subir_nivel() { seguimiento.al_subir_nivel(); }

void GestorCombate::agregar_enemigo(std::unique_ptr<Enemigo> enemigo) {
    if (!mapa.puede_ocupar(enemigo->get_hitbox())) {
        throw std::invalid_argument("Mapa '" + nombre_mapa +
                                    "': un enemigo se superpone con un obstaculo o una pared");
    }
    enemigos.emplace(id_enemigo, std::move(enemigo));
    ++id_enemigo;
}

void GestorCombate::crear_enemigo(const SpawnEnemigo& spawn) {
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

void GestorCombate::crear_pareja_vampiros(const SpawnEnemigo& spawn) {
    if (!spawn.posicion_pareja) {
        throw std::invalid_argument("Mapa '" + nombre_mapa +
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

void GestorCombate::avisar_muerte_a_pareja(const Enemigo& caido) {
    const std::optional<uint32_t> id_pareja = caido.get_id_pareja();
    if (!id_pareja) {
        return;
    }
    const auto it = enemigos.find(*id_pareja);
    if (it != enemigos.end() && !it->second->esta_caido()) {
        it->second->notificar_muerte_aliado();
    }
}

bool GestorCombate::enemigo_puede_ocupar(
        const Hitbox& hitbox, const Enemigo& enemigo,
        const std::unordered_map<uint32_t, Jugador>& jugadores) const {
    return colisiones.esta_libre_de_obstaculos(hitbox) &&
           !colisiona_con_enemigos(hitbox, &enemigo) &&
           !colisiones.hay_jugadores_en(hitbox, jugadores);
}

void GestorCombate::mover_enemigo(Enemigo& enemigo, const Posicion& futura,
                                  const std::unordered_map<uint32_t, Jugador>& jugadores) {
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

void GestorCombate::disparar(const Enemigo& origen, const Jugador& objetivo, float velocidad,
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
    ++id_proyectil;
}

void GestorCombate::actualizar(float delta_time, uint32_t nivel_actual,
                               std::unordered_map<uint32_t, Jugador>& jugadores,
                               ResultadoAccionCliente& resultado) {
    notificar_sangre(jugadores);
    actualizar_enemigos(delta_time, nivel_actual, jugadores, resultado);
    actualizar_proyectiles(delta_time, jugadores, resultado);
    eliminar_enemigos_muertos();
}

void GestorCombate::actualizar_enemigos(float delta_time, uint32_t nivel_actual,
                                        std::unordered_map<uint32_t, Jugador>& jugadores,
                                        ResultadoAccionCliente& resultado) {
    for (auto& [id, enemigo]: enemigos) {
        const bool esperaba_revivir = enemigo->esta_esperando_revivir();
        enemigo->actualizar_cooldown(delta_time);
        enemigo->actualizar(delta_time);

        if (esperaba_revivir && !enemigo->esta_esperando_revivir()) {
            resultado.envio_accion_en_mapa_a(id, nombre_mapa, AccionAnimada::REVIVIR,
                                             enemigo->get_direccion());
        }

        if (enemigo->debe_entregar_recompensa()) {
            const Posicion pos = enemigo->get_hitbox().get_posicion();
            if (enemigo->debe_droppear_oro()) {
                items_suelo.soltar(TipoObjeto::MONEDA_ORO, enemigo->sortear_oro(), pos, resultado);
            }
            if (enemigo->debe_droppear_plata()) {
                items_suelo.soltar(TipoObjeto::PLATA, 1, pos, resultado);
            }
            seguimiento.registrar_baja(*enemigo, nivel_actual);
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
                resultado.envio_accion_en_mapa_a(id, nombre_mapa, AccionAnimada::DISPARAR,
                                                 enemigo->get_direccion());
                disparar(*enemigo, *objetivo, disparo->velocidad, disparo->danio, disparo->tipo);
            } else {
                atacar_jugador(*enemigo, *objetivo, resultado);
            }
        }
    }
}

void GestorCombate::actualizar_proyectiles(float delta_time,
                                           std::unordered_map<uint32_t, Jugador>& jugadores,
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
                if (jugador.get_mapa() != nombre_mapa || jugador.esta_inconsciente()) {
                    continue;
                }
                if (proyectil.hitbox.colisiona_con(jugador.get_hitbox())) {
                    jugador.recibir_danio(proyectil.danio);
                    seguimiento.registrar_danio_recibido();
                    resultado.envio_accion_en_mapa_a(jugador.get_id(), nombre_mapa,
                                                     AccionAnimada::RECIBIR_GOLPE,
                                                     jugador.get_direccion());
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

Jugador* GestorCombate::elegir_objetivo(const Enemigo& enemigo,
                                        std::unordered_map<uint32_t, Jugador>& jugadores) const {
    Jugador* elegido = nullptr;
    float menor_distancia = DISTANCIA_INICIAL_OBJETIVO;

    for (auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() != nombre_mapa || jugador.esta_inconsciente()) {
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

void GestorCombate::atacar_jugador(Enemigo& enemigo, Jugador& objetivo,
                                   ResultadoAccionCliente& resultado) {
    if (!enemigo.atacar(objetivo)) {
        return;
    }
    seguimiento.registrar_danio_recibido();
    resultado.envio_accion_en_mapa_a(enemigo.get_id(), nombre_mapa, AccionAnimada::ATACAR,
                                     enemigo.get_direccion());
    resultado.envio_accion_en_mapa_a(objetivo.get_id(), nombre_mapa, AccionAnimada::RECIBIR_GOLPE,
                                     objetivo.get_direccion());
}

void GestorCombate::notificar_sangre(const std::unordered_map<uint32_t, Jugador>& jugadores) {
    for (const auto& [id, jugador]: jugadores) {
        if (jugador.get_mapa() != nombre_mapa || !jugador.esta_grave()) {
            continue;
        }
        for (auto& [id_enemigo_actual, enemigo]: enemigos) {
            if (enemigo->get_tipo() == TipoEnemigo::VAMPIRO) {
                notificar_sangre_en_zona(jugador.get_hitbox(), *enemigo);
            }
        }
    }
}

void GestorCombate::notificar_sangre_en_zona(const Hitbox& pos_sangre, Enemigo& vampiro) {
    if (vampiro.esta_esperando_revivir() &&
        vampiro.get_hitbox().distancia_a(pos_sangre) <= RADIO_DETECCION_SANGRE) {
        vampiro.notificar_sangre_cercana();
    }
}

void GestorCombate::eliminar_enemigos_muertos() {
    for (auto it = enemigos.begin(); it != enemigos.end();) {
        if (it->second->debe_ser_eliminado()) {
            it = enemigos.erase(it);
        } else {
            ++it;
        }
    }
}

bool GestorCombate::atacar_en(const Hitbox& zona, const Jugador& jugador,
                              ResultadoAccionCliente& resultado) {
    for (auto& [id, enemigo]: enemigos) {
        if (!enemigo->es_atacable() || !enemigo->get_hitbox().colisiona_con(zona)) {
            continue;
        }
        enemigo->recibir_danio(jugador.get_danio());
        const bool cayo = enemigo->esta_caido();
        const AccionAnimada accion = cayo ? AccionAnimada::MORIR : AccionAnimada::RECIBIR_GOLPE;
        resultado.envio_accion_en_mapa_a(id, nombre_mapa, accion, enemigo->get_direccion());
        if (cayo) {
            avisar_muerte_a_pareja(*enemigo);
        }
        return true;
    }
    return false;
}

void GestorCombate::invocar_manada_orcos(const Hitbox& cerca_de,
                                         ResultadoAccionCliente& resultado) {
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

    resultado.a_mapa(nombre_mapa, MensajeChat{TipoChat::SISTEMA, EMISOR_MINA, MSG_MANADA_ORCOS});
}

bool GestorCombate::intentar_agregar_orco(const Posicion& posicion, uint32_t id_grupo) {
    const Hitbox hitbox(posicion, ANCHO_HITBOX_ORCO, ALTO_HITBOX_ORCO);
    if (!colisiones.esta_libre_de_obstaculos(hitbox)) {
        return false;
    }
    agregar_enemigo(
            std::make_unique<Orco>(id_enemigo, posicion, config.get_enemigos().orco, id_grupo));
    return true;
}

bool GestorCombate::hay_enemigo_de_tipo(TipoEnemigo tipo) const {
    return std::any_of(enemigos.begin(), enemigos.end(),
                       [tipo](const auto& entrada) { return entrada.second->get_tipo() == tipo; });
}

bool GestorCombate::colisiona_con_enemigos(const Hitbox& hitbox,
                                           const Enemigo* enemigo_a_comparar) const {
    for (const auto& [id, enemigo]: enemigos) {
        if (enemigo.get() == enemigo_a_comparar || !enemigo->esta_vivo() ||
            enemigo->esta_esperando_revivir()) {
            continue;
        }
        if (enemigo_a_comparar != nullptr &&
            enemigo_a_comparar->get_hitbox().colisiona_con(enemigo->get_hitbox())) {
            continue;
        }
        if (hitbox.colisiona_con(enemigo->get_hitbox())) {
            return true;
        }
    }
    return false;
}

std::vector<AvancePelea> GestorCombate::get_avances_pelea() {
    return seguimiento.recoger_avances();
}

std::vector<EnemigoDTO> GestorCombate::get_enemigos_dto() const {
    std::vector<EnemigoDTO> dtos;
    dtos.reserve(enemigos.size());
    for (const auto& [id, enemigo]: enemigos) {
        dtos.push_back(enemigo->get_dto());
    }
    return dtos;
}

std::vector<ProyectilDTO> GestorCombate::get_proyectiles_dto() const {
    std::vector<ProyectilDTO> dtos;
    dtos.reserve(proyectiles.size());
    for (const auto& [id, proyectil]: proyectiles) {
        const Posicion& pos = proyectil.hitbox.get_posicion();
        dtos.push_back(ProyectilDTO{id, proyectil.tipo, pos.get_x(), pos.get_y()});
    }
    return dtos;
}
