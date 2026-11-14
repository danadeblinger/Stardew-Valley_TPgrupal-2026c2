#ifndef CALAVERA_H
#define CALAVERA_H

#include "enemigo.h"

class Calavera: public Enemigo {
private:
    float temporizador_disparo;
    TipoLlama tipo_llama;

public:
    Calavera(uint32_t id, Posicion pos, TipoLlama tipo_llama,
        const ConfigCalavera& config);

    void recibir_danio(uint16_t cantidad) override;
    void actualizar(float delta_time) override;

    bool esta_esperando_revivir() const override;
    bool debe_ser_eliminado() override;
    bool debe_entregar_recompensa() override;
    void notificar_muerte_aliado() override;
    bool atacar(Personaje& objetivo) override;
    bool debe_droppear_oro() override;
    bool debe_droppear_plata() override;
    bool es_atacable() const override;

    uint16_t danio_llama;
    float velocidad_llama;

    // Para saber si debe disparar una llama en este tick
    bool debe_disparar(float& velocidad_llama, uint16_t& danio_llama, TipoLlama& llama) override;
};

#endif
