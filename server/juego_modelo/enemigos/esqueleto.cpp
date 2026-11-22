#include "esqueleto.h"

Esqueleto::Esqueleto(uint32_t id, Posicion pos, const ConfigEnemigo& config):
        Enemigo(id, TipoEnemigo::ESQUELETO, config.vida, config.danio, pos, ANCHO_HITBOX_ESQUELETO,
            ALTO_HITBOX_ESQUELETO, config.velocidad, config.rango_vision, config.rango_ataque, config.cooldown),
        esperando_revivir(false),
        temporizador_resurreccion(0),
        tiempo_espera(SEGUNDOS_REVIVIR_ESQUELETO) {}

void Esqueleto::recibir_danio(uint16_t cantidad) {
    if (!vivo || esperando_revivir)
        return;

    if (vida > cantidad) {
        vida -= cantidad;
    } else {
        vida = 0;
        esperando_revivir = true;
        temporizador_resurreccion = tiempo_espera;
        esta_moviendo = false;
    }
}

void Esqueleto::actualizar(float delta_time) {
    if (!esperando_revivir)
        return;

    temporizador_resurreccion -= delta_time;

    if (temporizador_resurreccion <= 0) {
        esperando_revivir = false;
        vida = max_vida;
        recompensa_entregada = false; 
    }
}

bool Esqueleto::esta_esperando_revivir() const { return esperando_revivir; }

bool Esqueleto::debe_ser_eliminado() { return false; }

void Esqueleto::notificar_muerte_aliado() { return; }

bool Esqueleto::atacar(Personaje& objetivo) {
    if (!puede_realizar_accion() || !esta_vivo() || esperando_revivir) {
        return false;
    }

    // Verifica si está al alcance cuerpo a cuerpo
    if (!esta_al_alcance(objetivo.get_hitbox())) {
        return false;
    }

    // Aplica el daño al objetivo (el jugador)
    objetivo.recibir_danio(danio_ataque);

    // Reinicia su propio cooldown de ataque
    reiniciar_cooldown();
    return true;
}

bool Esqueleto::debe_entregar_recompensa() {
    // Solo entrega recompensa la primera vez que cae al suelo
    if (esperando_revivir && !recompensa_entregada) {
        recompensa_entregada = true;
        return true;
    }
    return false;
}
bool Esqueleto::debe_droppear_plata() { return false; }

bool Esqueleto::debe_droppear_oro() { return rng.evaluar_probabilidad(PROBABILIDAD_ORO_ESQUELETO); }
