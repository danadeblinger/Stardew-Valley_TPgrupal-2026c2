#include "inventario.h"

#include <algorithm>
#include <numeric>

Inventario::Inventario(uint8_t capacidad_maxima, uint8_t apilamiento_maximo):
        capacidad_maxima(capacidad_maxima),
        apilamiento_maximo(apilamiento_maximo),
        casilleros(capacidad_maxima) {}

bool Inventario::guardar(TipoObjeto objeto, Calidad calidad, uint8_t cantidad) {
    if (!hay_lugar_para(objeto, calidad, cantidad)) {
        return false;
    }

    uint8_t restante = cantidad;

    // Primero se completan los casilleros que ya tienen ese objeto con esa calidad
    for (auto& casillero: casilleros) {
        if (restante == 0) {
            break;
        }
        if (!casillero.esta_vacio() && casillero.objeto == objeto && casillero.calidad == calidad) {
            uint8_t a_guardar =
                    std::min<uint8_t>(apilamiento_maximo - casillero.cantidad, restante);
            casillero.cantidad += a_guardar;
            restante -= a_guardar;
        }
    }

    // Lo que sobra va a casilleros vacios
    for (auto& casillero: casilleros) {
        if (restante == 0) {
            break;
        }
        if (casillero.esta_vacio()) {
            uint8_t a_guardar = std::min(apilamiento_maximo, restante);
            casillero = Casillero{objeto, calidad, a_guardar};
            restante -= a_guardar;
        }
    }
    return true;
}

std::optional<Casillero> Inventario::retirar(uint8_t indice, uint8_t cantidad) {
    if (indice >= casilleros.size() || cantidad == 0) {
        return std::nullopt;
    }

    Casillero& casillero = casilleros[indice];
    if (casillero.esta_vacio() || cantidad > casillero.cantidad) {
        return std::nullopt;
    }

    const Casillero retirado{casillero.objeto, casillero.calidad, cantidad};
    casillero.cantidad -= cantidad;
    if (casillero.cantidad == 0) {
        casillero = Casillero{};
    }

    return retirado;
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

const Casillero& Inventario::operator[](uint8_t indice) const { return casilleros[indice]; }


std::vector<Casillero> Inventario::retirar_objetos(TipoObjeto objeto, uint8_t cantidad,
                                                   Calidad calidad_minima) {
    std::vector<Casillero> retirados;
    uint8_t restante = cantidad;

    for (uint8_t i = 0; i < capacidad_maxima && restante > 0; ++i) {
        if (casilleros[i].esta_vacio() || casilleros[i].objeto != objeto ||
            casilleros[i].calidad < calidad_minima) {
            continue;
        }

        const uint8_t a_retirar = std::min(restante, casilleros[i].cantidad);
        const Calidad calidad = casilleros[i].calidad;
        retirar(i, a_retirar);
        retirados.push_back(Casillero{objeto, calidad, a_retirar});
        restante -= a_retirar;
    }

    return retirados;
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

uint32_t Inventario::contar(TipoObjeto objeto) const {
    return std::accumulate(casilleros.begin(), casilleros.end(), uint32_t{0},
                           [objeto](uint32_t total, const auto& casillero) -> uint32_t {
                               if (casillero.esta_vacio() || casillero.objeto != objeto) {
                                   return total;
                               }
                               return total + casillero.cantidad;
                           });
}

std::optional<Casillero> Inventario::obtener(uint8_t indice) const {
    if (indice >= casilleros.size() || casilleros[indice].esta_vacio()) {
        return std::nullopt;
    }
    return casilleros[indice];
}

void Inventario::cargar_desde(const InventarioDTO& dto) {
    casilleros.clear();
    casilleros.resize(capacidad_maxima);

    for (uint8_t i = 0; i < dto.casilleros.size(); ++i) {
        const CasilleroDTO& c = dto.casilleros[i];
        if (!c.esta_vacio && c.objeto != TipoObjeto::NINGUNO && c.cantidad > 0) {
            casilleros[i] = Casillero{c.objeto, c.calidad, c.cantidad};
        }
    }
}
