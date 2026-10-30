#include "inventario.h"

#include <algorithm>

Inventario::Inventario(uint8_t capacidad_maxima, uint8_t apilamiento_maximo):
        capacidad_maxima(capacidad_maxima),
        apilamiento_maximo(apilamiento_maximo),
        casilleros(capacidad_maxima), modificado(true) {}

uint8_t Inventario::guardar(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) {
    // Buscamos si hay un slot con ese objeto
    for (auto& casillero: casilleros) {
        if (!casillero.esta_vacio() && casillero.objeto == objeto && casillero.calidad == calidad) {
            uint8_t disponible = apilamiento_maximo - casillero.cantidad;
            uint8_t cant_a_guardar = std::min(disponible, cantidad);
            casillero.cantidad += cant_a_guardar;
            cantidad -= cant_a_guardar;
            if (cantidad == 0) {
                return 0;
            }
        }
    }

    // Guardamos en un casillero vacio
    for (auto& casillero: casilleros) {
        if (casillero.esta_vacio()) {
            uint8_t cant_a_guardar = std::min(apilamiento_maximo, cantidad);
            casillero = Casillero{objeto, calidad, cant_a_guardar};
            cantidad -= cant_a_guardar;
            if (cantidad == 0) {
                return 0;
            }
        }
    }

    return cantidad;
}

std::optional<Casillero> Inventario::retirar(uint8_t indice, uint8_t cantidad) {
    if (indice >= casilleros.size() || cantidad == 0) {
        return std::nullopt;
    }

    Casillero& casillero = casilleros[indice];
    if (casillero.esta_vacio() || cantidad > casillero.cantidad) {
        return std::nullopt;
    }

    Casillero retirado{casillero.objeto, casillero.calidad, cantidad};
    casillero.cantidad -= cantidad;
    if (casillero.cantidad == 0) {
        casillero = Casillero{};
    }
    return retirado;
}

std::optional<Casillero> Inventario::operator[](uint8_t indice) const {
    if (indice >= casilleros.size() || casilleros[indice].esta_vacio()) {
        return std::nullopt;
    }
    return casilleros[indice];
}

bool Inventario::tiene_lugar_libre() const {
    return std::any_of(casilleros.begin(), casilleros.end(),
                       [](const Casillero& casillero) { return casillero.esta_vacio(); });
}

bool Inventario::hay_lugar_para(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) const {
    uint32_t disponible = 0;
    for (const auto& casillero: casilleros) {
        if (casillero.esta_vacio()) {
            disponible += apilamiento_maximo;
        } else if (casillero.objeto == objeto && casillero.calidad == calidad) {
            disponible += apilamiento_maximo - casillero.cantidad;
        }
    }
    return disponible >= cantidad;
}
InventarioDTO Inventario::get_dto() const {
    InventarioDTO dto;
    dto.capacidad_maxima = capacidad_maxima;

    for (const auto& casillero: casilleros) {
        CasilleroDTO casillero_dto;
        casillero_dto.objeto = casillero.esta_vacio() ? TipoObjeto::NINGUNO : casillero.objeto;
        casillero_dto.calidad = casillero.calidad;
        casillero_dto.cantidad = casillero.cantidad;
        casillero_dto.esta_vacio = casillero.esta_vacio();
        dto.casilleros.push_back(casillero_dto);
    }
    return dto;
}
std::optional<InventarioDTO> Inventario::get_dto_si_cambio() {
    if (!modificado) {
        return std::nullopt;
    }
    modificado = false;
    return get_dto();
}

void Inventario::marcar_modificado() { modificado = true; }

Inventario::~Inventario() {}
