#include "vampiro.h"

#include <random>

Vampiro::Vampiro(uint32_t id, GeneroVampiro genero, Posicion pos):
        Enemigo(id, TipoEnemigo::VAMPIRO, 150, (genero == GeneroVampiro::VAMPIRO ? 25 : 15), pos,
                14, 20, (genero == GeneroVampiro::VAMPIRA ? 55 : 40.0),  // Vampira más rápida
                140, 22, 0.7),
        genero(genero),
        en_frenesi(false),
        esperando_revivir_por_sangre(false),
        temporizador_revivir_sangre(0),
        velocidad_base(velocidad),
        danio_base(danio_ataque) {}

void Vampiro::vincular_pareja(std::shared_ptr<Vampiro> otra_pareja) { pareja = otra_pareja; }

void Vampiro::activar_frenesi() {
    if (en_frenesi)
        return;
    en_frenesi = true;

    if (genero == GeneroVampiro::VAMPIRA) {
        velocidad = velocidad_base * 2;
    } else {
        danio_ataque = danio_base * 2;
    }
}
bool Vampiro::atacar(Personaje& objetivo) {
    if (!puede_realizar_accion() || !esta_vivo() || esperando_revivir_por_sangre) {
        return false;
    }

    if (!esta_al_alcance(objetivo.get_hitbox())) {
        return false;
    }

    objetivo.recibir_danio(danio_ataque);

    reiniciar_cooldown();
    return true;
}

void Vampiro::recibir_danio(uint16_t cantidad) {
    if (!vivo || esperando_revivir_por_sangre)
        return;

    if (vida > cantidad) {
        vida -= cantidad;
    } else {
        vida = 0;
        esperando_revivir_por_sangre = true;

        if (pareja && pareja->esta_vivo()) {
            pareja->notificar_muerte_aliado();
        }
    }
}

void Vampiro::notificar_muerte_aliado() { activar_frenesi(); }

void Vampiro::notificar_sangre_cercana() {
    if (esperando_revivir_por_sangre) {
        // Si hay sangre cerca, arranca el contador para revivir
        temporizador_revivir_sangre = 25;
    }
}

void Vampiro::actualizar(float delta_time) {
    if (!esperando_revivir_por_sangre)
        return;

    if (temporizador_revivir_sangre > 0) {
        temporizador_revivir_sangre -= delta_time;
        if (temporizador_revivir_sangre <= 0) {
            esperando_revivir_por_sangre = false;
            vida = max_vida;
        }
    }
}

bool Vampiro::esta_esperando_revivir() const { return esperando_revivir_por_sangre; }

bool Vampiro::debe_ser_eliminado() {
    return !vivo && recompensa_entregada && !esperando_revivir_por_sangre;
}

bool Vampiro::debe_entregar_recompensa() {
    if (esperando_revivir_por_sangre && !recompensa_entregada) {
        recompensa_entregada = true;
        return true;
    }
    return false;
}

bool Vampiro::debe_droppear_oro() {
    return true;  // pero deberia tener una probabilidad
}

bool Vampiro::debe_droppear_plata() { return false; }
