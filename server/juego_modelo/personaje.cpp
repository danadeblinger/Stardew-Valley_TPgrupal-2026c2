#include "personaje.h"

Personaje::Personaje(uint32_t id, uint16_t vida_inicial, uint16_t danio, Posicion posicion,
                     float ancho_hitbox, float alto_hitbox, float velocidad, float cooldown_inicial,
                     float rango_accion):
        id(id),
        mapa_actual(""),
        hitbox(posicion, ancho_hitbox, alto_hitbox),
        velocidad(velocidad),
        direccion(Direccion::ABAJO),
        esta_moviendo(false),
        vida(vida_inicial),
        max_vida(vida_inicial),
        danio_ataque(danio),
        vivo(true),
        cooldown_accion(cooldown_inicial),
        tiempo_desde_ultima_accion(cooldown_inicial),
        rango_accion(rango_accion) {}

uint32_t Personaje::get_id() const { return id; }

const Hitbox& Personaje::get_hitbox() const { return hitbox; }

bool Personaje::esta_moviendose() const { return esta_moviendo; }

const std::string& Personaje::get_mapa() const { return mapa_actual; }

uint16_t Personaje::get_vida() const { return vida; }

uint16_t Personaje::get_max_vida() const { return max_vida; }

bool Personaje::esta_vivo() const { return vivo; }

bool Personaje::esta_al_alcance(const Hitbox& objetivo) const {
    return hitbox.distancia_a(objetivo) <= rango_accion;
}

void Personaje::set_mapa(const std::string& nombre_mapa) { mapa_actual = nombre_mapa; }
Direccion Personaje::get_direccion() const { return direccion; }

void Personaje::iniciar_movimiento(Direccion nueva_direccion) {
    direccion = nueva_direccion;
    esta_moviendo = true;
}
void Personaje::detener_movimiento() { esta_moviendo = false; }

void Personaje::mover_a(const Posicion& nueva_posicion) {
    hitbox.actualizar_posicion(nueva_posicion);
}

void Personaje::actualizar_cooldown(float delta_time) {
    if (tiempo_desde_ultima_accion < cooldown_accion) {
        tiempo_desde_ultima_accion += delta_time;
    }
}

bool Personaje::puede_realizar_accion() const {
    return vivo && (tiempo_desde_ultima_accion >= cooldown_accion);
}

void Personaje::reiniciar_cooldown() { tiempo_desde_ultima_accion = 0; }

void Personaje::orientar_hacia(const Posicion& posicion_objetivo) {
    direccion = hitbox.get_posicion().calcular_direccion_hacia(posicion_objetivo);
}
