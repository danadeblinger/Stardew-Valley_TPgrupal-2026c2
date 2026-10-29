#include "inventario.h"

#include <algorithm>
#include <utility>

Inventario::Inventario(uint8_t capacidad_maxima, uint8_t apilamiento_maximo):
        capacidad_maxima(capacidad_maxima),
        apilamiento_maximo(apilamiento_maximo),
        inventario(capacidad_maxima) {}


bool Inventario::guardar_objeto(std::unique_ptr<Objeto> objeto_a_guardar,
                                uint8_t cantidad_a_guardar) {

    for (auto& slot: inventario) {
        if (!slot.esta_vacio() && slot.objeto->get_tipo() == objeto_a_guardar->get_tipo()) {
            uint8_t espacio_disponible = apilamiento_maximo - slot.cantidad;
            if (cantidad_a_guardar <= espacio_disponible) {
                slot.cantidad += cantidad_a_guardar;
                return true;
            }
        }
    }

    // Si no se pudo apilar, buscamos casillero vacio
    if (cantidad_a_guardar <= apilamiento_maximo) {
        auto it = std::find_if(inventario.begin(), inventario.end(),
                               [](const Casillero& slot) { return slot.esta_vacio(); });

        if (it != inventario.end()) {
            it->objeto = std::move(objeto_a_guardar);
            it->cantidad = cantidad_a_guardar;
            return true;
        }
    }

    return false;
}

bool Inventario::retirar_objeto(uint8_t indice, TipoObjeto& objeto_a_retirar,
                                uint8_t cantidad_a_sacar) {
    if (indice >= inventario.size() || inventario[indice].esta_vacio()) {
        return false;
    }

    Casillero& slot = inventario[indice];
    if (cantidad_a_sacar > slot.cantidad) {
        return false;
    }

    objeto_a_retirar = slot.objeto->get_tipo();

    if (cantidad_a_sacar == slot.cantidad) {
        slot.objeto = nullptr;
        slot.cantidad = 0;
    } else {
        slot.cantidad -= cantidad_a_sacar;
    }
    return true;
}

bool Inventario::esta_lleno() const { return inventario.size() == capacidad_maxima; }


InventarioDTO Inventario::get_dto() const {
    InventarioDTO dto;
    dto.capacidad_maxima = this->capacidad_maxima;

    for (const auto& slot: inventario) {
        CasilleroDTO slot_dto;
        if (slot.esta_vacio()) {
            slot_dto.objeto = TipoObjeto::NINGUNO;
            slot_dto.cantidad = 0;
            slot_dto.esta_vacio = true;
        } else {
            slot_dto.objeto = slot.objeto->get_tipo();
            slot_dto.cantidad = slot.cantidad;
            slot_dto.esta_vacio = false;
        }
        dto.casilleros.push_back(slot_dto);
    }

    return dto;
}

Inventario::~Inventario() {}
