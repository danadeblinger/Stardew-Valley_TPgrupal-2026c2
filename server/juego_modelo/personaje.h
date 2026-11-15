#ifndef PERSONAJE_H
#define PERSONAJE_H

#include <cstdint>
#include <string>

#include "common/common_direccion.h"

#include "hitbox.h"

class Personaje {
protected:
    uint32_t id;
    std::string mapa_actual;
    Hitbox hitbox;
    float velocidad;
    Direccion direccion;
    bool esta_moviendo;
    uint16_t vida;
    uint16_t max_vida;
    uint16_t danio_ataque;
    bool vivo;
    float rango_accion;     // en pixeles
    float cooldown_accion;  // en segundos
    float tiempo_desde_ultima_accion;

public:
    Personaje(uint32_t id, uint16_t vida_inicial, uint16_t danio, Posicion posicion,
              float ancho_hitbox, float alto_hitbox, float velocidad, float cooldown_inicial,
              float rango_accion);

    uint32_t get_id() const;
    const Hitbox& get_hitbox() const;
    bool esta_moviendose() const;
    const std::string& get_mapa() const;
    uint16_t get_vida() const;
    uint16_t get_max_vida() const;
    bool esta_vivo() const;

    bool esta_al_alcance(const Hitbox& objetivo) const;
    void set_mapa(const std::string& nombre_mapa);
    void iniciar_movimiento(Direccion nueva_direccion);
    void detener_movimiento();
    void mover_a(const Posicion& nueva_posicion);

    void actualizar_cooldown(float delta_time);
    bool puede_realizar_accion() const;
    void reiniciar_cooldown();

    void orientar_hacia(const Posicion& posicion_objetivo);
    Direccion get_direccion() const;

    virtual uint16_t get_danio() const = 0;
    virtual void recibir_danio(uint16_t cantidad) = 0;
    virtual Posicion calcular_proxima_posicion(float delta_time) = 0;

    Personaje(const Personaje&) = delete;
    Personaje& operator=(const Personaje&) = delete;

    virtual ~Personaje() = default;
};

#endif
