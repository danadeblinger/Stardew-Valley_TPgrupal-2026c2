#include "gestor_combate.h"

#include <optional>
#include <stdexcept>
#include <utility>
#include <algorithm>

#include "server/juego_modelo/jugador.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"
#include "server/juego_modelo/enemigos/calavera.h"
#include "server/juego_modelo/enemigos/esqueleto.h"
#include "server/juego_modelo/enemigos/orco.h"
#include "server/juego_modelo/enemigos/vampiro.h"

GestorCombate::GestorCombate(MundoMapa& mundo, const ConfiguracionJuego& config, RNG& rng):
        mundo(mundo),
        config(config),
        rng(rng),
        id_enemigo(INICIO_ID_ENEMIGO),
        id_proyectil(1),
        racha_esqueletos(0),
        ultima_sala_esqueleto(SIN_SALA_ESQUELETO),
        id_grupo_manada(INICIO_ID_GRUPO_MANADA),
        sala_con_calavera(false),
        danio_recibido_en_sala(false) {}

void GestorCombate::limpiar() {
    enemigos.clear();
    proyectiles.clear();
}

void GestorCombate::cargar_nivel() {
    sala_con_calavera = hay_enemigo_de_tipo(TipoEnemigo::CALAVERA);
    danio_recibido_en_sala = false;
}

void GestorCombate::reiniciar_caverna() {
    reiniciar_seguimiento_pelea();
}

void GestorCombate::subir_nivel() {
    registrar_sala_sin_danio();
}

void GestorCombate::enviar_accion(uint32_t id_personaje, AccionAnimada accion, Direccion direccion,
                                  ResultadoAccionCliente& resultado) const {
    resultado.a_mapa(mundo.get_nombre(), AccionRealizadaMensaje{id_personaje, accion, direccion});
}

void GestorCombate::agregar_enemigo(std::unique_ptr<Enemigo> enemigo) {
    if (!mundo.get_mapa().puede_ocupar(enemigo->get_hitbox())) {
        throw std::invalid_argument("Mapa '" + mundo.get_nombre() +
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

// Los ids de la pareja son consecutivos y cada uno guarda el del otro
void GestorCombate::crear_pareja_vampiros(const SpawnEnemigo& spawn) {
    if (!spawn.posicion_pareja) {
        throw std::invalid_argument("Mapa '" + mundo.get_nombre() +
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


// Intenta mover el enemigo y si no entra prueba solo en x y solo en y
// Si ninguno entra, el enemigo deja de caminar
void GestorCombate::mover_enemigo(Enemigo& enemigo, const Posicion& futura) {
    const Posicion actual = enemigo.get_hitbox().get_posicion();
    const Posicion candidatas[] = {futura, Posicion(futura.get_x(), actual.get_y()),
                                   Posicion(actual.get_x(), futura.get_y())};
    for (const Posicion& candidata: candidatas) {
        Hitbox hitbox = enemigo.get_hitbox();
        hitbox.actualizar_posicion(candidata);
        if (mundo.es_zona_libre_de_obstaculos(hitbox)) {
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

void GestorCombate::actualizar(float delta_time, Jugadores& jugadores,
                               ResultadoAccionCliente& resultado) {
    notificar_sangre(jugadores);
    actualizar_enemigos(delta_time, jugadores, resultado);
    actualizar_proyectiles(delta_time, jugadores, resultado);
    eliminar_enemigos_muertos();
}

void GestorCombate::actualizar_enemigos(float delta_time, Jugadores& jugadores,
                                        ResultadoAccionCliente& resultado) {
    for (auto& [id, enemigo]: enemigos) {
        const bool esperaba_revivir = enemigo->esta_esperando_revivir();
        enemigo->actualizar_cooldown(delta_time);
        enemigo->actualizar(delta_time);

        if (esperaba_revivir && !enemigo->esta_esperando_revivir()) {
            enviar_accion(id, AccionAnimada::REVIVIR, enemigo->get_direccion(), resultado);
        }

        if (enemigo->debe_entregar_recompensa()) {
            const Posicion pos = enemigo->get_hitbox().get_posicion();
            if (enemigo->debe_droppear_oro()) {
                mundo.soltar_item(TipoObjeto::MONEDA_ORO, enemigo->sortear_oro(), pos, resultado);
            }
            if (enemigo->debe_droppear_plata()) {
                mundo.soltar_item(TipoObjeto::PLATA, 1, pos, resultado);
            }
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

        mover_enemigo(*enemigo, enemigo->calcular_proxima_posicion(delta_time));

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

void GestorCombate::actualizar_proyectiles(float delta_time, Jugadores& jugadores,
                                           ResultadoAccionCliente& resultado) {
    const std::string& nombre_mapa = mundo.get_nombre();

    for (auto it = proyectiles.begin(); it != proyectiles.end();) {
        Proyectil& proyectil = it->second;
        proyectil.tiempo_vida -= delta_time;

        const Posicion pos = proyectil.hitbox.get_posicion();
        proyectil.hitbox.actualizar_posicion(
                Posicion(pos.get_x() + proyectil.direccion.x * proyectil.velocidad * delta_time,
                         pos.get_y() + proyectil.direccion.y * proyectil.velocidad * delta_time));

        bool eliminar =
                proyectil.tiempo_vida <= 0 || !mundo.get_mapa().puede_ocupar(proyectil.hitbox);

        if (!eliminar) {
            for (auto& [id, jugador]: jugadores) {
                if (jugador.get_mapa() != nombre_mapa || jugador.esta_inconsciente()) {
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

Jugador* GestorCombate::elegir_objetivo(const Enemigo& enemigo, Jugadores& jugadores) const {
    const std::string& nombre_mapa = mundo.get_nombre();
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

Jugador* GestorCombate::elegir_objetivo(const Enemigo& enemigo, Jugadores& jugadores) const {
    const std::string& nombre_mapa = mundo.get_nombre();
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
    danio_recibido_en_sala = true;
    enviar_accion(enemigo.get_id(), AccionAnimada::ATACAR, enemigo.get_direccion(), resultado);
    enviar_accion(objetivo.get_id(), AccionAnimada::RECIBIR_GOLPE, objetivo.get_direccion(),
                  resultado);
}

void GestorCombate::notificar_sangre(const Jugadores& jugadores) {
    const std::string& nombre_mapa = mundo.get_nombre();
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

bool GestorCombate::atacar_en(const Hitbox& zona, Jugador& jugador,
                              ResultadoAccionCliente& resultado) {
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
            registrar_baja_para_set(*enemigo);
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

    resultado.a_mapa(mundo.get_nombre(),
                     MensajeChat{TipoChat::SISTEMA, EMISOR_MINA, MSG_MANADA_ORCOS});
}

bool GestorCombate::intentar_agregar_orco(const Posicion& posicion, uint32_t id_grupo) {
    const Hitbox hitbox(posicion, ANCHO_HITBOX_ORCO, ALTO_HITBOX_ORCO);
    if (!mundo.es_zona_libre_de_obstaculos(hitbox)) {
        return false;
    }
    agregar_enemigo(
            std::make_unique<Orco>(id_enemigo, posicion, config.get_enemigos().orco, id_grupo));
    return true;
}

void GestorCombate::registrar_baja_para_set(const Enemigo& enemigo) {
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
void GestorCombate::registrar_esqueleto_caido() {
    const uint32_t nivel_actual = mundo.get_nivel_actual();
    if (nivel_actual == ultima_sala_esqueleto) {
        return;  // otro de la misma sala no suma
    }

    const bool es_consecutiva =
            ultima_sala_esqueleto != SIN_SALA_ESQUELETO && nivel_actual == ultima_sala_esqueleto + 1;

    racha_esqueletos = es_consecutiva ? racha_esqueletos + 1 : 1;
    ultima_sala_esqueleto = nivel_actual;
    avances_pelea_pendientes.push_back(AvancePelea{INDICE_REQ_PELEA_ESQUELETOS, racha_esqueletos});
}

// Vampiros distintos de la misma pareja
void GestorCombate::registrar_vampiro_caido(const Enemigo& vampiro) {
    const std::optional<uint32_t> id_pareja = vampiro.get_id_pareja();

    if (!id_pareja) {
        return;
    }

    std::set<uint32_t>& caidos =
            vampiros_caidos_por_pareja[std::min(vampiro.get_id(), *id_pareja)];
    caidos.insert(vampiro.get_id());
    avances_pelea_pendientes.push_back(
            AvancePelea{INDICE_REQ_PELEA_VAMPIROS, static_cast<uint32_t>(caidos.size())});
}

// Orcos del mismo grupo
void GestorCombate::registrar_orco_caido(const Enemigo& orco) {
    const std::optional<uint32_t> grupo = orco.get_id_grupo();

    if (!grupo) {
        return;
    }

    avances_pelea_pendientes.push_back(
            AvancePelea{INDICE_REQ_PELEA_ORCOS, ++orcos_caidos_por_grupo[*grupo]});
}

// Se llama al dejar una sala por la escalera
void GestorCombate::registrar_sala_sin_danio() {
    if (sala_con_calavera && !danio_recibido_en_sala) {
        avances_pelea_pendientes.push_back(
            AvancePelea{INDICE_REQ_PELEA_CALAVERAS, PELEA_CALAVERAS_REQUERIDAS});
    }
}

void GestorCombate::reiniciar_seguimiento_pelea() {
    racha_esqueletos = 0;
    ultima_sala_esqueleto = SIN_SALA_ESQUELETO;
    orcos_caidos_por_grupo.clear();
    vampiros_caidos_por_pareja.clear();
}

bool GestorCombate::hay_enemigo_de_tipo(TipoEnemigo tipo) const {
    return std::any_of(enemigos.begin(), enemigos.end(), [tipo](const auto& entrada) {
        return entrada.second->get_tipo() == tipo;
    });
}

std::vector<AvancePelea> GestorCombate::get_avances_pelea() {
    std::vector<AvancePelea> pendientes = std::move(avances_pelea_pendientes);
    avances_pelea_pendientes.clear();
    return pendientes;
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
