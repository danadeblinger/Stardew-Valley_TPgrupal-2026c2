#ifndef ENEMIGO_VISUAL_H
#define ENEMIGO_VISUAL_H

#include <SDL2pp/SDL2pp.hh>

#include "client/sprites/base/animacion.h"
#include "common/common_constantes.h"
#include "common/common_dtos.h"

#include "catalogo_sprites_enemigos.h"

// Estado de presentacion de un enemigo
// traduce lo que dice el servidor a que animacion mostrar
// Cuanto tarda un enemigo en desvanecerse despues de terminar su animacion de muerte
constexpr float DURACION_DESVANECIDO_ENEMIGO = 0.6F;

class EnemigoVisual {
private:
    TipoEnemigo tipo;
    float x;
    float y;
    bool mirando_izquierda;
    bool moviendose;
    bool caido;
    bool en_servidor;
    EstadoVisual estado;
    Animacion animacion;

    EstadoVisual estado_base() const;
    void cambiar_estado(EstadoVisual nuevo);
    bool es_de_un_solo_disparo() const;
    bool se_repite() const;

public:
    explicit EnemigoVisual(const EnemigoDTO& dto);
    void sincronizar(const EnemigoDTO& dto);
    void marcar_ausente();
    void reaccionar(AccionAnimada accion);
    void avanzar(float segundos, int frames_del_estado);
    int frame(int frames_del_estado) const;
    bool termino_de_morir(int frames_del_estado) const;
    bool termino_de_desvanecerse(int frames_del_estado) const;
    float tiempo_estado() const;

    bool esta_en_servidor() const;
    TipoEnemigo get_tipo() const;
    EstadoVisual get_estado() const;
    bool esta_mirando_izquierda() const;
    SDL2pp::Point get_centro_pantalla() const;
};

#endif
