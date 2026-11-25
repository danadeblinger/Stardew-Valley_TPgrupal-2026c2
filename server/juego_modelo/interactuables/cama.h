#ifndef CAMA_H
#define CAMA_H

#include <cstdint>

#include "interactuable.h"
#include "server/persistencia/datos_persistencia.h"

// Cama de la cabaña que al hacerle click le ofrece al jugador irse a dormir
class Cama: public Interactuable {
private:
    std::string duenio;
    Posicion punto_aparicion;
public:
    Cama(uint32_t id, const Hitbox& hitbox, const std::string& duenio, const Posicion& punto_aparicion);
    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;

    bool obtener_punto_aparicion_de(const std::string& nombre_duenio, Posicion& aparicion) const override;
    DataCama obtener_data() const;
};

#endif
