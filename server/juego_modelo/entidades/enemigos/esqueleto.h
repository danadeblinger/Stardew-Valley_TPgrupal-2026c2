#ifndef ESQUELETO_H
#define ESQUELETO_H

#include "enemigo.h"

class Esqueleto: public Enemigo {
private:
    bool esperando_revivir;
    float temporizador_resurreccion;
    float tiempo_espera;  // en segundos

public:
    Esqueleto(uint32_t id, Posicion pos, const ConfigEnemigo& config);
    void recibir_danio(uint16_t cantidad) override;
    void actualizar(float delta_time) override;
    bool esta_esperando_revivir() const override;
    bool debe_ser_eliminado() override;
    bool debe_entregar_recompensa() override;
    void notificar_muerte_aliado() override;
    bool atacar(Personaje& objetivo) override;
    bool debe_droppear_oro() override;
    bool debe_droppear_plata() override;
};

#endif
