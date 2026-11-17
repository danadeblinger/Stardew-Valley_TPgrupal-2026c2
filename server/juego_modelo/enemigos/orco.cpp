#include "orco.h"

Orco::Orco(uint32_t id, Posicion pos, const ConfigEnemigo& config):
        Enemigo(id, TipoEnemigo::ORCO, config.vida, config.danio, pos, 
            ANCHO_HITBOX_ORCO, ALTO_HITBOX_ORCO, config.velocidad,
            config.rango_vision, config.rango_ataque, config.cooldown) {}

void Orco::recibir_danio(uint16_t cantidad) {
    if (!vivo)
        return;

    if (vida > cantidad) {
        vida -= cantidad;
    } else {
        vida = 0;
        vivo = false;
        esta_moviendo = false;
    }
}

void Orco::actualizar(float /*delta_time*/) { return; }

bool Orco::esta_esperando_revivir() const { return false; }

bool Orco::debe_ser_eliminado() { return !vivo && recompensa_entregada; }

bool Orco::atacar(Personaje& objetivo) {
    if (!puede_realizar_accion() || !esta_vivo()) {
        return false;
    }

    if (!esta_al_alcance(objetivo.get_hitbox())) {
        return false;
    }
    objetivo.recibir_danio(danio_ataque);

    reiniciar_cooldown();
    return true;
}

bool Orco::debe_entregar_recompensa() {
    if (!vivo && !recompensa_entregada) {
        recompensa_entregada = true;
        return true;
    }
    return false;
}

void Orco::notificar_muerte_aliado() { return; }

bool Orco::debe_droppear_oro() { return rng.evaluar_probabilidad(PROBABILIDAD_ORO_ORCO); }

bool Orco::debe_droppear_plata() { return rng.evaluar_probabilidad(PROBABILIDAD_PLATA_ORCO); }
