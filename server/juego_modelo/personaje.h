#ifndef PERSONAJE_H
#define PERSONAJE_H

#include <cstdint>

#include "common/common_direccion.h"
#include <string>
#include "hitbox.h"

class Personaje {
protected:
    uint32_t id;
    std::string mapa_actual;
    Hitbox hitbox;
    float velocidad;
    Direccion direccion;
    bool esta_moviendo;

public:
    Personaje(uint32_t id, Posicion posicion, float ancho_hitbox, float alto_hitbox, float velocidad);
    uint32_t get_id() const;
    const Hitbox& get_hitbox() const;
    bool esta_moviendose() const;

    const std::string& get_mapa() const;
    void set_mapa(const std::string& nombre_mapa);

    // delta_time: es el tiempo transcurrido entre dos iteraciones del Gameloop
    virtual Posicion mover(float delta_time) = 0;

    void iniciar_movimiento(Direccion direccion);
    void detener_movimiento();
    void actualizar_posicion(const Posicion& nueva_posicion);

    Personaje(const Personaje&) = delete;
    Personaje& operator=(const Personaje&) = delete;

    virtual ~Personaje() = default;
};

#endif
