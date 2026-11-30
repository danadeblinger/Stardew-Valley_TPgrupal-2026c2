#include "trampas.h"

#include "common/common_dtos.h"
#include "server/juego_modelo/mapas/mundo_mapa.h"

Trampas::Trampas(MundoMapa& mundo, ObjetosMundo& objetos):
        mundo(mundo), objetos(objetos), siguiente_id(INICIO_ID_TRAMPA) {}

void Trampas::agregar(const SpawnTrampa& spawn, const ConfigTrampas& config) {
    const ConfigTrampa& cfg =
            (spawn.tipo == TipoObjeto::TRAMPA_PINCHES) ? config.pinches : config.lanzallamas;
    const uint32_t id = siguiente_id++;
    trampas.emplace(id, Trampa(cfg));

    const Hitbox hitbox(spawn.posicion, TAMANIO_TILE, TAMANIO_TILE);
    ObjetoMundo obj{id, spawn.tipo, hitbox, false};
    obj.orientacion = spawn.orientacion;
    obj.clickeable = this;
    objetos.agregar(obj);
}

void Trampas::limpiar() { trampas.clear(); }

void Trampas::interactuar(uint32_t, Jugador& jugador, ResultadoAccionCliente& resultado) {
    resultado.a_jugador(jugador.get_id(),
                        MensajeChat{TipoChat::SISTEMA, EMISOR_CAVERNA, MSG_TRAMPA});
}

void Trampas::actualizar(float delta_time, std::unordered_map<uint32_t, Jugador>& jugadores,
                       ResultadoAccionCliente& resultado) {
    for (auto& [id, trampa]: trampas) {
        ObjetoMundo* obj = objetos.buscar(id);
        if (obj == nullptr) {
            continue;
        }

        if (trampa.actualizar(delta_time)) {
            const EstadoObjeto nuevo_estado = trampa.get_estado();
            obj->estado = nuevo_estado;
            resultado.a_mapa(mundo.get_nombre(), ObjetoActualizadoMensaje{id, nuevo_estado});
        }

        const uint16_t danio = trampa.danio_actual();
        if (danio == 0) {
            continue;
        }

        for (auto& [id_jugador, jugador]: jugadores) {
            const bool en_zona =
                    jugador.get_mapa() == mundo.get_nombre() && !jugador.esta_inconsciente() &&
                    obj->hitbox.contiene(jugador.get_hitbox().get_centro());
            if (en_zona && trampa.registrar_golpe(id_jugador)) {
                jugador.recibir_danio(danio);
                mundo.enviar_accion(id_jugador, AccionAnimada::RECIBIR_GOLPE,
                                    jugador.get_direccion(), resultado);
            }
        }
    }
}
