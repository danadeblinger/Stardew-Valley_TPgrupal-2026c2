#ifndef VAMPIRO_H
#define VAMPIRO_H

#include <memory>

#include "enemigo.h"

enum class GeneroVampiro { VAMPIRA, VAMPIRO };

class Vampiro: public Enemigo {
private:
    GeneroVampiro genero;
    bool en_frenesi;
    bool esperando_revivir_por_sangre;
    float temporizador_revivir_sangre;

    // Referencia a su pareja para enterarse si muere
    std::shared_ptr<Vampiro> pareja;

    // Valores base
    float velocidad_base;
    uint16_t danio_base;
    void activar_frenesi();

public:
    Vampiro(uint32_t id, GeneroVampiro genero, Posicion pos);

    void vincular_pareja(std::shared_ptr<Vampiro> otra_pareja);

    void recibir_danio(uint16_t cantidad) override;
    void actualizar(float delta_time) override;
    bool atacar(Personaje& objetivo) override;
    bool esta_esperando_revivir() const override;
    bool debe_ser_eliminado() override;
    bool debe_entregar_recompensa() override;
    void notificar_muerte_aliado() override;

    bool debe_droppear_oro() override;
    bool debe_droppear_plata() override;

    void notificar_sangre_cercana();
};

#endif
