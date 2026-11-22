#ifndef ORCO_H
#define ORCO_H
#include "enemigo.h"

class Orco: public Enemigo {
private:
    uint32_t id_grupo;
public:
    Orco(uint32_t id, Posicion pos, const ConfigEnemigo& config, uint32_t id_grupo);
    
    std::optional<uint32_t> get_id_grupo() const override;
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
