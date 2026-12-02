#ifndef INVENTARIO_H
#define INVENTARIO_H

#include <cstdint>
#include <optional>
#include <vector>

#include "common/common_dtos.h"

#include "casillero.h"

class Inventario {
private:
    uint8_t capacidad_maxima;
    uint8_t apilamiento_maximo;
    std::vector<Casillero> casilleros;

public:
    Inventario(uint8_t capacidad_maxima, uint8_t apilamiento_maximo);


    bool guardar(TipoObjeto objeto, Calidad calidad, uint8_t cantidad);

    std::optional<Casillero> retirar(uint8_t indice, uint8_t cantidad);

    bool hay_lugar_para(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const;

    std::vector<Casillero> retirar_objetos(TipoObjeto objeto, uint8_t cantidad,
                                           Calidad calidad_minima = Calidad::BASE);

    uint32_t contar(TipoObjeto objeto) const;

    std::optional<Casillero> obtener(uint8_t indice) const;

    const Casillero& operator[](uint8_t indice) const;

    void cargar_desde(const InventarioDTO& dto);
    InventarioDTO get_dto() const;
};

#endif
