#ifndef ENTIDAD_H
#define ENTIDAD_H

#include <cstdint>

#include "common/common_comandos.h"

#include "hitbox.h"

class Entidad {
protected:
    uint32_t id;
    Hitbox hitbox;
    float velocidad;
    Direccion direccion;
    bool esta_moviendo;

public:
    Entidad(uint32_t id, Posicion posicion, float ancho_hitbox, float alto_hitbox, float velocidad);
    uint32_t get_id() const;
    Posicion get_posicion() const;
    const Hitbox& get_hitbox() const;
    bool esta_moviendose() const;

    // delta_time: es el tiempo transcurrido entre dos iteraciones del Gameloop
    virtual Posicion mover(float delta_time) = 0;

    void iniciar_movimiento(Direccion direccion);
    void detener_movimiento();
    void actualizar_posicion(const Posicion& nueva_posicion);
    virtual ~Entidad();
};

#endif
