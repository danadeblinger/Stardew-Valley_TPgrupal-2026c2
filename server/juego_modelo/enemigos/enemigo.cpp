#include "enemigo.h"

Enemigo::Enemigo(uint32_t id, TipoEnemigo tipo, uint16_t vida, uint16_t danio, Posicion posicion,
                 float ancho, float alto, float velocidad, float rango_vision, float rango_ataque,
                 float cooldown):
        Personaje(id, vida, danio, posicion, ancho, alto, velocidad, cooldown, rango_ataque),
        tipo(tipo),
        rango_vision(rango_vision),
        tiene_objetivo(false),
        posicion_objetivo(0, 0),
        recompensa_entregada(false) {}

TipoEnemigo Enemigo::get_tipo() const { return tipo; }

void Enemigo::actualizar_objetivo(bool hay_objetivo, const Posicion& pos_objetivo) {
    tiene_objetivo = hay_objetivo;
    if (hay_objetivo) {
        posicion_objetivo = pos_objetivo;
        orientar_hacia(pos_objetivo);
    }
}

Posicion Enemigo::calcular_proxima_posicion(float delta_time) {
    if (!tiene_objetivo) {
        esta_moviendo = false;
        return hitbox.get_posicion();
    }

    Posicion pos_actual = hitbox.get_posicion();
    float distancia = pos_actual.distancia_hasta(posicion_objetivo);

    if (distancia <= rango_accion || distancia > rango_vision) {
        esta_moviendo = false;
        return pos_actual;
    }

    esta_moviendo = true;

    direccion = pos_actual.calcular_direccion_hacia(posicion_objetivo);

    return pos_actual.avanzar_hacia(posicion_objetivo, velocidad * delta_time);
}

uint16_t Enemigo::get_danio() const { return danio_ataque; }

bool Enemigo::recompensa_fue_entregada() const { return recompensa_entregada; }

void Enemigo::recompensa_ya_entregada() { recompensa_entregada = true; }

bool Enemigo::ve_a(const Hitbox& objetivo) const {
    return hitbox.distancia_a(objetivo) <= rango_vision;
}

// Caido = muerto o que esperando revivir (esqueleto/vampiro)
bool Enemigo::esta_caido() const { return !esta_vivo() || esta_esperando_revivir(); }

bool Enemigo::es_atacable() const { return !esta_caido(); }

EnemigoDTO Enemigo::get_dto() const {
    const Posicion& pos = hitbox.get_posicion();
    return EnemigoDTO{id, tipo, pos.get_x(), pos.get_y(), direccion, esta_moviendo, esta_caido()};
}


std::optional<uint32_t> Enemigo::get_id_pareja() const { return std::nullopt; }

std::optional<uint32_t> Enemigo::get_id_grupo() const { return std::nullopt; }

uint8_t Enemigo::sortear_oro() {
    return static_cast<uint8_t>(rng.obtener_entre(ORO_DROP_MINIMO, ORO_DROP_MAXIMO));
}

std::optional<DisparoLlama> Enemigo::debe_disparar() { return std::nullopt; }

void Enemigo::notificar_sangre_cercana() {}
