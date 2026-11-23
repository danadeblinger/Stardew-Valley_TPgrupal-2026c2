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

    // Guarda la cantidad completa o no modifica nada.
    // Devuelve false si no entra entera.
    bool guardar(TipoObjeto objeto, Calidad calidad, uint8_t cantidad);

    // Retira cantidad unidades del casillero índice.
    // Devuelve true si tuvo éxito y carga los datos en casillero_a_retirar.
    // Devuelve false si el casillero no existe, está vacío o no tiene tantas unidades.
    std::optional<Casillero> retirar(uint8_t indice, uint8_t cantidad);

    bool hay_lugar_para(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const;

    bool tiene_lugar_libre() const;

    std::optional<Casillero> obtener(uint8_t indice) const;

    const Casillero& operator[](uint8_t indice) const;

    void cargar_desde(const InventarioDTO& dto);
    InventarioDTO get_dto() const;
};

#endif
