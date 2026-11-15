#include "jugador_visual.h"

#include <algorithm>

JugadorVisual::JugadorVisual(const JugadorDTO& dto):
        x(dto.x),
        y(dto.y),
        mirando_izquierda(false),
        moviendose(false),
        en_servidor(true),
        estado(EstadoJugador::QUIETO),
        tiempo(0) {
    sincronizar(dto);
}

EstadoJugador JugadorVisual::estado_base() const {
    return moviendose ? EstadoJugador::CAMINANDO : EstadoJugador::QUIETO;
}

bool JugadorVisual::es_de_un_solo_disparo() const {
    return estado != EstadoJugador::QUIETO && estado != EstadoJugador::CAMINANDO;
}

// Las acciones duran lo mismo que el cooldown del jugador para que no se pisen
float JugadorVisual::duracion_frame() const {
    return es_de_un_solo_disparo() ? DURACION_FRAME_ACCION_JUGADOR : DURACION_FRAME_ANIMACION;
}

void JugadorVisual::mirar_hacia(Direccion direccion) {
    if (direccion == Direccion::IZQUIERDA) {
        mirando_izquierda = true;
    } else if (direccion == Direccion::DERECHA) {
        mirando_izquierda = false;
    }
}

void JugadorVisual::cambiar_estado(EstadoJugador nuevo) {
    if (nuevo != estado) {
        estado = nuevo;
        tiempo = 0;
    }
}

void JugadorVisual::iniciar_accion(EstadoJugador nuevo, Direccion direccion) {
    mirar_hacia(direccion);
    estado = nuevo;
    tiempo = 0;
}

void JugadorVisual::sincronizar(const JugadorDTO& dto) {
    x = dto.x;
    y = dto.y;
    moviendose = dto.esta_moviendose;
    en_servidor = true;
    mirar_hacia(dto.dir);
    if (!es_de_un_solo_disparo()) {
        cambiar_estado(estado_base());
    }
}

void JugadorVisual::marcar_ausente() { en_servidor = false; }

void JugadorVisual::reaccionar(AccionAnimada accion, Direccion direccion) {
    switch (accion) {
        case AccionAnimada::ATACAR:
            iniciar_accion(EstadoJugador::ATACANDO, direccion);
            break;
        case AccionAnimada::PICAR:
            iniciar_accion(EstadoJugador::PICANDO, direccion);
            break;
        case AccionAnimada::CAVAR:
            iniciar_accion(EstadoJugador::CAVANDO, direccion);
            break;
        case AccionAnimada::REGAR:
            iniciar_accion(EstadoJugador::REGANDO, direccion);
            break;
        default:
            break;  // golpe, muerte y demas todavia no tienen animacion de jugador
    }
}

void JugadorVisual::avanzar(float segundos, int frames_del_estado) {
    tiempo += segundos;
    if (es_de_un_solo_disparo() && tiempo >= frames_del_estado * duracion_frame()) {
        cambiar_estado(estado_base());
    }
}

int JugadorVisual::frame(int frames_del_estado) const {
    const int transcurridos = static_cast<int>(tiempo / duracion_frame());
    if (!es_de_un_solo_disparo()) {
        return transcurridos % frames_del_estado;  // idle y caminar se repiten
    }
    return std::min(transcurridos, frames_del_estado - 1);
}

bool JugadorVisual::esta_en_servidor() const { return en_servidor; }
EstadoJugador JugadorVisual::get_estado() const { return estado; }
bool JugadorVisual::esta_mirando_izquierda() const { return mirando_izquierda; }

SDL2pp::Point JugadorVisual::get_centro_pantalla() const {
    return SDL2pp::Point(static_cast<int>((x + MITAD_ANCHO_HITBOX_JUGADOR) * ESCALA_MUNDO),
                         static_cast<int>((y + MITAD_ALTO_HITBOX_JUGADOR) * ESCALA_MUNDO));
}
