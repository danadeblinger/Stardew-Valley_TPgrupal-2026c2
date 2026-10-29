#ifndef INVENTARIO_H
#define INVENTARIO_H

#include <cstdint>
#include <memory>
#include <vector>

#include "common/common_dtos.h"

#include "casillero.h"

class Inventario {
private:
    uint8_t capacidad_maxima;
    uint8_t apilamiento_maximo;
    std::vector<Casillero> inventario;

public:
    Inventario(uint8_t capacidad_maxima, uint8_t apilamiento_maximo);

    bool guardar_objeto(std::unique_ptr<Objeto> objeto_a_guardar, uint8_t cantidad_a_guardar);
    bool retirar_objeto(uint8_t indice, TipoObjeto& objeto_a_retirar, uint8_t cantidad_a_sacar);
    bool esta_lleno() const;

    InventarioDTO get_dto() const;
    ~Inventario();
};

#endif
