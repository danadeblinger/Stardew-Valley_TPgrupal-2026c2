#include "minerales.h"

#include "common/common_dtos.h"
#include "server/juego_modelo/entidades/jugador.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

Minerales::Minerales(MundoMapa& mundo, ObjetosMundo& objetos):
        mundo(mundo), objetos(objetos), siguiente_id(INICIO_ID_MINERAL) {}

void Minerales::agregar(const SpawnMineral& spawn) {
    const uint32_t id = siguiente_id++;
    Mineral mineral(spawn.tipo);
    const TipoObjeto tipo_roca = mineral.get_tipo_roca();
    minerales.emplace(id, mineral);

    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    ObjetoMundo obj{id, tipo_roca, hitbox, true};
    obj.clickeable= this;
    obj.trabajable = this;
    objetos.agregar(obj);
}

void Minerales::limpiar() { minerales.clear(); }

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
        resultado.a_mapa(mundo.get_nombre(), ObjetoEliminadoMensaje{id});
        mundo.soltar_mineral_roto(recurso, pos, jugador, resultado);
        return true;
    }

    const EstadoObjeto nuevo_estado = it->second.get_estado();
    obj->estado = nuevo_estado;
    resultado.a_mapa(mundo.get_nombre(), ObjetoActualizadoMensaje{id, nuevo_estado});
    return true;
}

bool Minerales::responde_a(uint32_t, TipoObjeto herramienta) const {
    return herramienta == TipoObjeto::PICO;
}

void Minerales::interactuar(uint32_t, Jugador& jugador, ResultadoAccionCliente& resultado) {
    resultado.a_jugador(jugador.get_id(),
                        MensajeChat{TipoChat::SISTEMA, EMISOR_MINA, MSG_MINERAL_USAR_PICO});
}