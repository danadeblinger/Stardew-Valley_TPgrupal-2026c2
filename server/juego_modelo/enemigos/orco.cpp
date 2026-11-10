#include "orco.h"

Orco::Orco(uint32_t id, Posicion pos):
        Enemigo(id, TipoEnemigo::ORCO, 100, 15, pos, 16, 20, 40.0, 130, 22, 0.8) {}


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

bool Orco::debe_droppear_oro() {
    // aca vemos si dio justo en el porcentaje
    // por ahora devolvemos true
    return true;
}

bool Orco::debe_droppear_plata() {
    // aca vemos si dio justo el 20%
    // por ahora devolvemos false
    return false;
}
