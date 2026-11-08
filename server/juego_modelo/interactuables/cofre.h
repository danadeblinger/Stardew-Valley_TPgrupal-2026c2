#ifndef COFRE_H
#define COFRE_H

#include <cstdint>
#include <string>

#include "server/juego_modelo/inventario.h"
#include "server/juego_modelo/jugador.h"

#include "interactuable.h"


class Cofre: public Interactuable {
private:
    std::string nombre_duenio;  // "" si es de alguna mazmorra
    Inventario inventario_cofre;

public:
    Cofre(uint32_t id, const Hitbox& hitbox, const std::string& nombre_duenio);

    void interactuar(Jugador& jugador, ResultadoAccionCliente& resultado) override;

    void actualizar(float delta_time, MundoMapa& mundo,
                    ResultadoAccionCliente& resultado) override {
        return;
    }
    void al_terminar_dia(ResultadoAccionCliente& resultado) override { return; }
    bool debe_ser_eliminado() const override { return false; }

    bool guardar(const std::string& nombre_jugador, TipoObjeto objeto, Calidad calidad,
                 uint8_t cantidad);
    bool retirar(const std::string& nombre_jugador, uint8_t indice, uint8_t cantidad,
                 Casillero& casillero_a_retirar);
    bool pertenece_a(const std::string& nombre_jugador) const;
    CofreDTO get_dto() const;
};

#endif
