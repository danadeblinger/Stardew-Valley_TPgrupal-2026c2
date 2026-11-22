#ifndef ENEMIGO_H
#define ENEMIGO_H

#include <cstdint>
#include <optional>

#include "common/common_constantes.h"
#include "common/common_dtos.h"
#include "common/posicion.h"
#include "server/juego_modelo/RNG.h"
#include "server/juego_modelo/configuracion_juego.h"
#include "server/juego_modelo/personaje.h"

struct DisparoLlama {
    float velocidad;
    uint16_t danio;
    TipoLlama tipo;
};

class Enemigo: public Personaje {
protected:
    TipoEnemigo tipo;
    float rango_vision;
    bool tiene_objetivo;
    Posicion posicion_objetivo;
    bool recompensa_entregada;
    RNG rng;  // para sortear drops

public:
    Enemigo(uint32_t id, TipoEnemigo tipo, uint16_t vida, uint16_t danio, Posicion posicion,
            float ancho, float alto, float velocidad, float rango_vision, float rango_ataque,
            float cooldown);

    Posicion calcular_proxima_posicion(float delta_time) override;
    uint16_t get_danio() const override;

    virtual void actualizar(float delta_time) = 0;
    virtual bool esta_esperando_revivir() const = 0;
    virtual bool debe_ser_eliminado() = 0;
    virtual bool debe_entregar_recompensa() = 0;
    virtual void notificar_muerte_aliado() = 0;
    virtual bool atacar(Personaje& objetivo) = 0;
    virtual bool debe_droppear_oro() = 0;
    virtual bool debe_droppear_plata() = 0;
    virtual std::optional<DisparoLlama> debe_disparar();
    virtual bool es_atacable() const;
    virtual void notificar_sangre_cercana();

    EnemigoDTO get_dto() const;

    void actualizar_objetivo(bool hay_objetivo, const Posicion& pos_objetivo);
    TipoEnemigo get_tipo() const;
    bool recompensa_fue_entregada() const;
    void recompensa_ya_entregada();
    bool ve_a(const Hitbox& objetivo) const;
    bool esta_caido() const;

    // Los enemigos que viven en pareja devuelven el id de la otra
    virtual std::optional<uint32_t> get_id_pareja() const;

     // Los orcos devuelven el grupo al que pertenecen
    virtual std::optional<uint32_t> get_id_grupo() const;

    // Cantidad de oro que suelta si debe_droppear_oro() dio true
    uint8_t sortear_oro();
};


#endif
