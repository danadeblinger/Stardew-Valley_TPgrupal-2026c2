#ifndef JUGADOR_VISUAL_H
#define JUGADOR_VISUAL_H

#include <SDL2pp/SDL2pp.hh>

#include "common/common_constantes.h"
#include "common/common_dtos.h"

#include "catalogo_sprites_jugador.h"

// Estado de presentación de un jugador
// MUY PARECIDO A enemigo_visual, después conviene juntarlos de alguna manera
class JugadorVisual {
private:
    float x;
    float y;
    bool mirando_izquierda;
    bool moviendose;
    bool en_servidor;
    EstadoJugador estado;
    float tiempo;

    EstadoJugador estado_base() const;
    bool es_de_un_solo_disparo() const;
    float duracion_frame() const;
    void mirar_hacia(Direccion direccion);
    void cambiar_estado(EstadoJugador nuevo);
    void iniciar_accion(EstadoJugador nuevo, Direccion direccion);

public:
    explicit JugadorVisual(const JugadorDTO& dto);

    void sincronizar(const JugadorDTO& dto);
    void marcar_ausente();
    void reaccionar(AccionAnimada accion, Direccion direccion);
    void avanzar(float segundos, int frames_del_estado);
    int frame(int frames_del_estado) const;

    bool esta_en_servidor() const;
    EstadoJugador get_estado() const;
    bool esta_mirando_izquierda() const;
    SDL2pp::Point get_centro_pantalla() const;
};

#endif
