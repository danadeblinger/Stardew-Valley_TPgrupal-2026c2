#include "minerales.h"

#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/gestores/gestor_combate.h"
#include "server/juego_modelo/mapas/gestores/gestor_items_suelo.h"

Minerales::Minerales(const std::string& nombre_mapa, ObjetosMundo& objetos,
                     GestorItemsSuelo& items_suelo, GestorCombate& combate,
                     const ConfiguracionJuego& config, RNG& rng):
        nombre_mapa(nombre_mapa),
        objetos(objetos),
        items_suelo(items_suelo),
        combate(combate),
        config(config),
        rng(rng),
        siguiente_id(INICIO_ID_MINERAL) {}

void Minerales::agregar(const SpawnMineral& spawn) {
    const ConfigMineral* cfg = config.get_mineral(spawn.tipo);
    if (cfg == nullptr) {
        throw std::invalid_argument("Tipo de mineral desconocido");
    }

    const uint32_t id = siguiente_id++;
    Mineral mineral(*cfg);
    const TipoObjeto tipo_roca = mineral.get_tipo_roca();
    minerales.emplace(id, mineral);

    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    ObjetoMundo obj{id, tipo_roca, hitbox, true};
    obj.clickeable = this;
    obj.trabajable = this;
    objetos.agregar(obj);
}

void Minerales::limpiar() { minerales.clear(); }

void Minerales::soltar_recurso(TipoObjeto recurso, const Posicion& pos, const Jugador& jugador,
                               ResultadoAccionCliente& resultado) {
    if (recurso == TipoObjeto::LAPISLAZULI &&
        rng.evaluar_probabilidad(PROBABILIDAD_ROTURA_LAPISLAZULI)) {
        resultado.a_jugador(jugador.get_id(),
                            MensajeChat{TipoChat::SISTEMA, EMISOR_MINA, MSG_LAPISLAZULI_ROTO});
        return;
    }

    items_suelo.soltar(recurso, 1, pos, resultado);

    if (recurso == TipoObjeto::PLATA && rng.evaluar_probabilidad(PROBABILIDAD_MANADA_ORCOS)) {
        combate.invocar_manada_orcos(jugador.get_hitbox(), resultado);
    }
}

bool Minerales::trabajar(uint32_t id, TipoObjeto herramienta, Jugador& jugador,
                         ResultadoAccionCliente& resultado) {
    if (herramienta != TipoObjeto::PICO) {
        return false;
    }
    const auto it = minerales.find(id);
    ObjetoMundo* obj = objetos.buscar(id);
    if (it == minerales.end() || obj == nullptr || it->second.esta_roto()) {
        return false;
    }

    it->second.picar();

    if (it->second.esta_roto()) {
        const TipoObjeto recurso = it->second.get_recurso();
        const Posicion pos = obj->hitbox.get_posicion();
        minerales.erase(it);
        objetos.quitar(id);
        resultado.a_mapa(nombre_mapa, ObjetoEliminadoMensaje{id});
        soltar_recurso(recurso, pos, jugador, resultado);
        return true;
    }

    const EstadoObjeto nuevo_estado = it->second.get_estado();
    obj->estado = nuevo_estado;
    resultado.a_mapa(nombre_mapa, ObjetoActualizadoMensaje{id, nuevo_estado});
    return true;
}

bool Minerales::responde_a(uint32_t, TipoObjeto herramienta) const {
    return herramienta == TipoObjeto::PICO;
}

void Minerales::interactuar(uint32_t, Jugador& jugador, ResultadoAccionCliente& resultado) {
    resultado.a_jugador(jugador.get_id(),
                        MensajeChat{TipoChat::SISTEMA, EMISOR_MINA, MSG_MINERAL_USAR_PICO});
}
