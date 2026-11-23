#ifndef CAMA_H
#define CAMA_H

#include <cstdint>

#include "interactuable.h"

// Cama de la cabaña que al hacerle click le ofrece al jugador irse a dormir
class Cama: public Interactuable {
public:
    Cama(uint32_t id, const Hitbox& hitbox);
    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;
};

#endif
