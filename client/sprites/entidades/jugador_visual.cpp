#include "jugador_visual.h"

JugadorVisual::JugadorVisual(const JugadorDTO& dto):
        x(dto.x),
        y(dto.y),
        mirando_izquierda(false),
        moviendose(false),
        inconsciente(false),
        en_servidor(true),
        estado(EstadoJugador::QUIETO),
        estilo(EstiloPelo::LONG),
        animacion() {
    sincronizar(dto);
}

EstadoJugador JugadorVisual::estado_base() const {
    if (inconsciente) {
        return EstadoJugador::MURIENDO;
    }
    return moviendose ? EstadoJugador::CAMINANDO : EstadoJugador::QUIETO;
}

bool JugadorVisual::es_de_un_solo_disparo() const {
    return estado != EstadoJugador::QUIETO && estado != EstadoJugador::CAMINANDO &&
           estado != EstadoJugador::MURIENDO;
}

// idle y caminar se repiten
bool JugadorVisual::se_repite() const {
    return estado == EstadoJugador::QUIETO || estado == EstadoJugador::CAMINANDO;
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
        animacion.reiniciar();
    }
}

void JugadorVisual::iniciar_accion(EstadoJugador nuevo, Direccion direccion) {
    mirar_hacia(direccion);
    estado = nuevo;
    animacion.reiniciar();
}

void JugadorVisual::sincronizar(const JugadorDTO& dto) {
    x = dto.x;
    y = dto.y;

    moviendose = dto.esta_moviendose;
    inconsciente = dto.esta_inconsciente;
    en_servidor = true;
    estilo = dto.estilo_pelo;
    ropa = dto.ropa;
    mirar_hacia(dto.dir);

    if (inconsciente || !es_de_un_solo_disparo()) {
        cambiar_estado(estado_base());
    }
}

void JugadorVisual::marcar_ausente() { en_servidor = false; }

void JugadorVisual::reaccionar(AccionAnimada accion, Direccion direccion) {
    if (inconsciente) {
        return;
    }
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
            break;
    }
}

void JugadorVisual::avanzar(float segundos, int frames_del_estado) {
    animacion.avanzar(segundos);
    if (es_de_un_solo_disparo() && animacion.termino(frames_del_estado, duracion_frame())) {
        cambiar_estado(estado_base());
    }
}

int JugadorVisual::frame(int frames_del_estado) const {
    return animacion.frame(frames_del_estado, duracion_frame(), se_repite());
}

EstiloPelo JugadorVisual::get_estilo_pelo() { return estilo; }

bool JugadorVisual::esta_en_servidor() const { return en_servidor; }

EstadoJugador JugadorVisual::get_estado() const { return estado; }

bool JugadorVisual::esta_mirando_izquierda() const { return mirando_izquierda; }

SDL2pp::Point JugadorVisual::get_centro_pantalla() const {
    return SDL2pp::Point(static_cast<int>((x + MITAD_ANCHO_HITBOX_JUGADOR) * ESCALA_MUNDO),
                         static_cast<int>((y + MITAD_ALTO_HITBOX_JUGADOR - OFFSET_VISUAL_PIES_Y) *
                                          ESCALA_MUNDO));
}

float JugadorVisual::get_y_pies() const { return y + ALTO_HITBOX_JUGADOR; }
