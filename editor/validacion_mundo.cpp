#include "validacion_mundo.h"

#include <algorithm>
#include <queue>
#include <string>

namespace {

constexpr std::array<const char*, 4> NPCS_REQUERIDOS = {"marnie", "clint", "pierre", "robin"};

int indice_de(const std::string& nombre) {
    for (int i = 0; i < CANTIDAD_MAPAS_MUNDO; ++i) {
        if (nombre == NOMBRES_MAPAS_MUNDO[i]) {
            return i;
        }
    }
    return -1;
}

std::string en(int x, int y) { return "(" + std::to_string(x) + ", " + std::to_string(y) + ")"; }

bool dentro(const Mapa& mapa, int x, int y) {
    return x >= 0 && y >= 0 && x < mapa.ancho && y < mapa.alto;
}

template <typename Lista, typename Condicion>
bool alguno_en_el_mundo(const Mundo& mundo, Lista Mapa::*lista, Condicion condicion) {
    return std::any_of(mundo.mapas.begin(), mundo.mapas.end(), [&](const Mapa& mapa) {
        return std::any_of((mapa.*lista).begin(), (mapa.*lista).end(), condicion);
    });
}

void validar_tipos(const Mundo& mundo, std::vector<std::string>& errores) {
    for (int i = 0; i < CANTIDAD_MAPAS_MUNDO; ++i) {
        if (mundo.mapas[i].tipo != TIPOS_MAPAS_MUNDO[i]) {
            errores.push_back("El mapa '" + std::string(NOMBRES_MAPAS_MUNDO[i]) +
                              "' tiene que ser de tipo '" +
                              NOMBRES_TIPO_MAPA[TIPOS_MAPAS_MUNDO[i]] + "'");
        }
    }
}

void validar_portales(const Mundo& mundo, std::vector<std::string>& errores) {
    for (const Mapa& mapa: mundo.mapas) {
        for (const Portal& portal: mapa.portales) {
            const std::string desc =
                    "'" + mapa.nombre + "': el portal en " + en(portal.x, portal.y);
            if (portal.ancho <= 0 || portal.alto <= 0) {
                errores.push_back(desc + " no tiene tamaño");
            } else if (portal.x < 0 || portal.y < 0 || portal.x + portal.ancho > mapa.ancho ||
                       portal.y + portal.alto > mapa.alto) {
                errores.push_back(desc + " se sale del mapa");
            }
            // La escalera solo sube de nivel, no lleva a otro mapa
            if (portal.escalera) {
                continue;
            }
            const int destino = indice_de(portal.destino);
            if (destino < 0) {
                errores.push_back(desc + " lleva a '" + portal.destino +
                                  "', que no es un mapa del mundo");
            } else if (!dentro(mundo.mapas[destino], portal.destino_x, portal.destino_y)) {
                errores.push_back(desc + " llega a " + en(portal.destino_x, portal.destino_y) +
                                  ", que queda fuera de '" + portal.destino + "'");
            }
        }
    }
}

void validar_apariciones(const Mundo& mundo, std::vector<std::string>& errores) {
    for (const int indice: {MAPA_GRANJA, MAPA_CABANA, MAPA_CAVERNA}) {
        if (mundo.mapas[indice].apariciones.empty()) {
            errores.push_back("'" + mundo.mapas[indice].nombre +
                              "' necesita al menos un punto de aparición");
        }
    }
    for (const Mapa& mapa: mundo.mapas) {
        for (const Aparicion& aparicion: mapa.apariciones) {
            if (!dentro(mapa, aparicion.x, aparicion.y)) {
                errores.push_back("'" + mapa.nombre + "': la aparición en " +
                                  en(aparicion.x, aparicion.y) + " está fuera del mapa");
            }
        }
    }
}

void validar_camas(const Mundo& mundo, int camas_minimas, std::vector<std::string>& errores) {
    const int camas = static_cast<int>(mundo.mapas[MAPA_CABANA].camas.size());
    if (camas < camas_minimas) {
        errores.push_back("La cabaña tiene " + std::to_string(camas) + " camas y hacen falta " +
                          std::to_string(camas_minimas) + " (una por jugador)");
    }
}

void validar_comerciantes(const Mundo& mundo, std::vector<std::string>& errores) {
    for (const char* requerido: NPCS_REQUERIDOS) {
        const bool esta = alguno_en_el_mundo(mundo, &Mapa::npcs, [&](const NPC& npc) {
            return npc.tipo == requerido;
        });
        if (!esta) {
            errores.push_back(std::string("Falta el comerciante '") + requerido + "'");
        }
    }
}

void validar_sets(const Mundo& mundo, std::vector<std::string>& errores) {
    for (const char* requerido: SETS_COMUNITARIOS) {
        const bool esta = alguno_en_el_mundo(mundo, &Mapa::sets_comunitarios,
                                             [&](const SetComunitario& set) {
                                                 return set.set == requerido;
                                             });
        if (!esta) {
            errores.push_back(std::string("Falta el set del centro comunitario '") + requerido +
                              "'");
        }
    }
}

void validar_caverna(const Mundo& mundo, std::vector<std::string>& errores) {
    const std::vector<Portal>& portales = mundo.mapas[MAPA_CAVERNA].portales;
    const bool hay_escalera =
            std::any_of(portales.begin(), portales.end(), [](const Portal& p) { return p.escalera; });
    const bool hay_salida =
            std::any_of(portales.begin(), portales.end(), [](const Portal& p) { return !p.escalera; });
    if (!hay_escalera) {
        errores.push_back("La caverna no tiene una escalera para pasar de nivel "
                          "(portal con \"Es escalera\")");
    }
    if (!hay_salida) {
        errores.push_back("La caverna no tiene un portal de salida");
    }
}

// Desde la granja (donde empieza el jugador) tiene que poder llegarse a todos los mapas
void validar_alcanzabilidad(const Mundo& mundo, std::vector<std::string>& errores) {
    std::array<bool, CANTIDAD_MAPAS_MUNDO> visitado{};
    std::queue<int> pendientes;
    visitado[MAPA_GRANJA] = true;
    pendientes.push(MAPA_GRANJA);
    while (!pendientes.empty()) {
        const int actual = pendientes.front();
        pendientes.pop();
        for (const Portal& portal: mundo.mapas[actual].portales) {
            const int destino = indice_de(portal.destino);
            if (portal.escalera || destino < 0 || visitado[destino]) {
                continue;
            }
            visitado[destino] = true;
            pendientes.push(destino);
        }
    }
    for (int i = 0; i < CANTIDAD_MAPAS_MUNDO; ++i) {
        if (!visitado[i]) {
            errores.push_back("No se puede llegar a '" + std::string(NOMBRES_MAPAS_MUNDO[i]) +
                              "' desde la granja (falta un portal que lleve hasta ahí)");
        }
    }
}

}  // namespace

std::vector<std::string> validar_mundo(const Mundo& mundo, int camas_minimas) {
    std::vector<std::string> errores;
    validar_tipos(mundo, errores);
    validar_portales(mundo, errores);
    validar_apariciones(mundo, errores);
    validar_camas(mundo, camas_minimas, errores);
    validar_comerciantes(mundo, errores);
    validar_sets(mundo, errores);
    validar_caverna(mundo, errores);
    validar_alcanzabilidad(mundo, errores);
    return errores;
}
