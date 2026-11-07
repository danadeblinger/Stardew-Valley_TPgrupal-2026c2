#ifndef ENEMIGO_H
#define ENEMIGO_H

#include "common/posicion.h"
#include "server/juego_modelo/personaje.h"

enum class TipoEnemigo { ESQUELETO, ORCO, VAMPIRA, VAMPIRO, CALAVERA };

class Enemigo: public Personaje {
protected:
    TipoEnemigo tipo;
    float rango_vision;
    bool tiene_objetivo;
    Posicion posicion_objetivo;
    bool recompensa_entregada;

public:
    Enemigo(uint32_t id, TipoEnemigo tipo, uint16_t vida, uint16_t danio, Posicion posicion,
            float ancho, float alto, float velocidad, float rango_vision, float rango_ataque,
            float cooldown);

    Posicion calcular_proxima_posicion(float delta_time) override;

    virtual void actualizar(float delta_time) = 0;
    virtual bool esta_esperando_revivir() const = 0;
    virtual bool debe_ser_eliminado() = 0;
    virtual bool debe_entregar_recompensa() = 0;
    virtual void notificar_muerte_aliado() = 0;

    virtual bool debe_droppear_oro();
    virtual bool debe_droppear_plata();


    void actualizar_objetivo(bool hay_objetivo, const Posicion& pos_objetivo);
    TipoEnemigo get_tipo() const;
    bool recompensa_fue_entregada() const;
    void recompensa_ya_entregada();
};


#endif
