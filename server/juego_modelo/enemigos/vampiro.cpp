#include "vampiro.h"

Vampiro::Vampiro(uint32_t id, GeneroVampiro genero, Posicion pos, uint32_t id_pareja,
                 const ConfigEnemigo& config):
        Enemigo(id, TipoEnemigo::VAMPIRO, config.vida, config.danio, pos, ANCHO_HITBOX_VAMPIRO, 
            ALTO_HITBOX_VAMPIRO, config.velocidad, config.rango_vision, config.rango_ataque, config.cooldown),
        genero(genero),
        en_frenesi(false),
        esperando_revivir_por_sangre(false),
        temporizador_revivir_sangre(0),
        id_pareja(id_pareja),
        velocidad_base(velocidad),
        danio_base(danio_ataque) {}

void Vampiro::activar_frenesi() {
    if (en_frenesi)
        return;
    en_frenesi = true;
    if (genero == GeneroVampiro::VAMPIRA) {
        velocidad = velocidad_base * MULTIPLICADOR_FRENESI;
    } else {
        danio_ataque = danio_base * MULTIPLICADOR_FRENESI;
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
        esta_moviendo = false;
    }
}

void Vampiro::notificar_muerte_aliado() { activar_frenesi(); }

// Solo arma el temporizador si no estaba corriendo, si no cada golpe lo reiniciaba
void Vampiro::notificar_sangre_cercana() {
    if (esperando_revivir_por_sangre && temporizador_revivir_sangre <= 0) {
        temporizador_revivir_sangre = SEGUNDOS_REVIVIR_VAMPIRO;
    }
}

void Vampiro::actualizar(float delta_time) {
    if (!esperando_revivir_por_sangre || temporizador_revivir_sangre <= 0)
        return;
    temporizador_revivir_sangre -= delta_time;
    if (temporizador_revivir_sangre <= 0) {
        esperando_revivir_por_sangre = false;
        vida = max_vida;
        recompensa_entregada = false;  // si lo vuelven a matar, vuelve a dar recompensa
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

bool Vampiro::debe_droppear_oro() { return rng.evaluar_probabilidad(PROBABILIDAD_ORO_VAMPIRO); }

bool Vampiro::debe_droppear_plata() { return false; }

std::optional<uint32_t> Vampiro::get_id_pareja() const { return id_pareja; }
