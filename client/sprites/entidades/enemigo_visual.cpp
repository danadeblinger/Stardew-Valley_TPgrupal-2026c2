#include "enemigo_visual.h"

#include <stdexcept>

EnemigoVisual::EnemigoVisual(const EnemigoDTO& dto):
        tipo(dto.tipo),
        x(dto.x),
        y(dto.y),
        mirando_izquierda(false),
        moviendose(false),
        caido(false),
        en_servidor(true),
        estado(EstadoVisual::QUIETO),
        animacion() {
    sincronizar(dto);
}

EstadoVisual EnemigoVisual::estado_base() const {
    if (caido) {
        return EstadoVisual::MURIENDO;
    }
    return moviendose ? EstadoVisual::CAMINANDO : EstadoVisual::QUIETO;
}

bool EnemigoVisual::es_de_un_solo_disparo() const {
    return estado == EstadoVisual::ATACANDO || estado == EstadoVisual::HERIDO;
}

void EnemigoVisual::cambiar_estado(EstadoVisual nuevo) {
    if (nuevo != estado) {
        estado = nuevo;
        animacion.reiniciar();
    }
}

void EnemigoVisual::sincronizar(const EnemigoDTO& dto) {
    x = dto.x;
    y = dto.y;
    moviendose = dto.esta_moviendose;
    caido = dto.esta_caido;
    en_servidor = true;
    if (dto.dir == Direccion::IZQUIERDA) {
        mirando_izquierda = true;
    } else if (dto.dir == Direccion::DERECHA) {
        mirando_izquierda = false;
    }
    if (!es_de_un_solo_disparo()) {
        cambiar_estado(estado_base());
    }
}

void EnemigoVisual::marcar_ausente() { en_servidor = false; }

void EnemigoVisual::reaccionar(AccionAnimada accion) {
    switch (accion) {
        case AccionAnimada::ATACAR:
            cambiar_estado(EstadoVisual::ATACANDO);
            break;
        case AccionAnimada::RECIBIR_GOLPE:
            cambiar_estado(EstadoVisual::HERIDO);
            break;
        case AccionAnimada::MORIR:
            caido = true;
            cambiar_estado(EstadoVisual::MURIENDO);
            break;
        case AccionAnimada::REVIVIR:
            caido = false;
            cambiar_estado(estado_base());
            break;
        default:
            break;
    }
}

void EnemigoVisual::avanzar(float segundos, int frames_del_estado) {
    animacion.avanzar(segundos);
    if (es_de_un_solo_disparo() && animacion.termino(frames_del_estado, DURACION_FRAME_ANIMACION)) {
        cambiar_estado(estado_base());
    }
}

int EnemigoVisual::frame(int frames_del_estado) const {
    return animacion.frame(frames_del_estado, DURACION_FRAME_ANIMACION, se_repite());
}

bool EnemigoVisual::termino_de_morir(int frames_del_estado) const {
    return estado == EstadoVisual::MURIENDO &&
           animacion.termino(frames_del_estado, DURACION_FRAME_ANIMACION);
}

float EnemigoVisual::tiempo_estado() const { return animacion.get_tiempo(); }

bool EnemigoVisual::termino_de_desvanecerse(int frames_del_estado) const {
    return estado == EstadoVisual::MURIENDO &&
           animacion.get_tiempo() >= static_cast<float>(frames_del_estado) *
                                             DURACION_FRAME_ANIMACION +
                                     DURACION_DESVANECIDO_ENEMIGO;
}

bool EnemigoVisual::esta_en_servidor() const { return en_servidor; }
TipoEnemigo EnemigoVisual::get_tipo() const { return tipo; }
EstadoVisual EnemigoVisual::get_estado() const { return estado; }
bool EnemigoVisual::esta_mirando_izquierda() const { return mirando_izquierda; }

SDL2pp::Point EnemigoVisual::get_centro_pantalla() const {
    float ancho = 0;
    float alto = 0;
    switch (get_tipo()) {
        case TipoEnemigo::ESQUELETO:
            ancho = ANCHO_HITBOX_ESQUELETO;
            alto = ALTO_HITBOX_ESQUELETO;
            break;
        case TipoEnemigo::ORCO:
            ancho = ANCHO_HITBOX_ORCO;
            alto = ALTO_HITBOX_ORCO;
            break;
        case TipoEnemigo::VAMPIRO:
            ancho = ANCHO_HITBOX_VAMPIRO;
            alto = ALTO_HITBOX_VAMPIRO;
            break;
        case TipoEnemigo::CALAVERA:
            ancho = ANCHO_HITBOX_CALAVERA;
            alto = ALTO_HITBOX_CALAVERA;
            break;
        default:
            throw std::invalid_argument("Tipo de enemigo desconocido");
    }
    return SDL2pp::Point(static_cast<int>((x + ancho / 2) * ESCALA_MUNDO),
                         static_cast<int>((y + alto / 2) * ESCALA_MUNDO));
}

// CUando esta solo quieto y caminando se repiten,
// se quedan en el ultimo frame cuando es atacar, herido y morir
bool EnemigoVisual::se_repite() const {
    return estado == EstadoVisual::QUIETO || estado == EstadoVisual::CAMINANDO;
}
