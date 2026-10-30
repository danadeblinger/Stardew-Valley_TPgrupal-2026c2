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
    bool modificado; 

public:
    Inventario(uint8_t capacidad_maxima, uint8_t apilamiento_maximo);

    // Devuelve la cantidad de unidades que no entraron (0 si se guardo todo correctamente)
    uint8_t guardar(TipoObjeto objeto, Calidad calidad, uint8_t cantidad);

    std::optional<Casillero> retirar(uint8_t indice, uint8_t cantidad);

    bool hay_lugar_para(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const;

    std::optional<Casillero> operator[](uint8_t indice) const;

    bool tiene_lugar_libre() const;  // hay algun casillero vacio

    InventarioDTO get_dto() const;
    std::optional<InventarioDTO> get_dto_si_cambio();

    void marcar_modificado();
    ~Inventario();
};

#endif
