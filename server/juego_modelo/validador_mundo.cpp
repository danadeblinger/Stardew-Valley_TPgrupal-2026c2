#include "validador_mundo.h"

#include <algorithm>
#include <cstddef>
#include <queue>
#include <unordered_set>

ValidadorMundo::ValidadorMundo(const Mapas& mapas, uint8_t camas_minimas):
        mapas(mapas), camas_minimas(camas_minimas) {}

std::vector<std::string> ValidadorMundo::validar() {
    errores.clear();

    validar_mapas_obligatorios();
    validar_tipos();
    validar_portales();
    validar_apariciones();
    validar_camas();
    validar_npcs();
    validar_sets();
    validar_caverna();
    validar_alcanzabilidad();

    // El orden de un unordered_map no es estable; ordenamos para que los mensajes lo sean
    std::sort(errores.begin(), errores.end());
    return errores;
}

const Mapa* ValidadorMundo::buscar(const char* nombre) const {
    const auto it = mapas.find(nombre);
    return it == mapas.end() ? nullptr : &it->second;
}

float ValidadorMundo::ancho_en_pixeles(const Mapa& mapa) {
    return static_cast<float>(mapa.get_ancho_tiles()) * TAMANIO_TILE;
}

float ValidadorMundo::alto_en_pixeles(const Mapa& mapa) {
    return static_cast<float>(mapa.get_alto_tiles()) * TAMANIO_TILE;
}

bool ValidadorMundo::posicion_dentro(const Mapa& mapa, const Posicion& pos) {
    return pos.get_x() >= 0 && pos.get_y() >= 0 && pos.get_x() < ancho_en_pixeles(mapa) &&
           pos.get_y() < alto_en_pixeles(mapa);
}

bool ValidadorMundo::zona_dentro(const Mapa& mapa, const Hitbox& zona) {
    const Posicion& pos = zona.get_posicion();
    return pos.get_x() >= 0 && pos.get_y() >= 0 &&
           pos.get_x() + zona.get_ancho() <= ancho_en_pixeles(mapa) &&
           pos.get_y() + zona.get_alto() <= alto_en_pixeles(mapa);
}

std::string ValidadorMundo::en_tiles(const Posicion& pos) {
    return "(" + std::to_string(static_cast<int>(pos.get_x() / TAMANIO_TILE)) + ", " +
           std::to_string(static_cast<int>(pos.get_y() / TAMANIO_TILE)) + ")";
}

void ValidadorMundo::validar_mapas_obligatorios() {
    for (const char* obligatorio: MAPAS_OBLIGATORIOS) {
        if (mapas.count(obligatorio) == 0) {
            errores.push_back(std::string("falta el mapa obligatorio '") + obligatorio + "'");
        }
    }
}

// El tipo del .toml decide el comportamiento (la granja se cultiva, la caverna genera niveles,
// la cabaña es donde se duerme). Si no coincide con el nombre, el mapa se carga pero no funciona.
void ValidadorMundo::validar_tipos() {
    const Mapa* granja = buscar(NOMBRE_MAPA_GRANJA);
    if (granja != nullptr && !granja->es_granja()) {
        errores.push_back("el mapa 'granja' no es de tipo granja (tipo = 0)");
    }
    const Mapa* cabana = buscar(NOMBRE_MAPA_INTERIOR_CABANA);
    if (cabana != nullptr && !cabana->es_interior_cabana()) {
        errores.push_back("el mapa 'interior_cabana' no es de tipo interior de cabana (tipo = 3)");
    }
    const Mapa* caverna = buscar(NOMBRE_MAPA_CAVERNA);
    if (caverna != nullptr && !caverna->es_caverna()) {
        errores.push_back("el mapa 'caverna' no es de tipo caverna (tipo = 2)");
    }
}

void ValidadorMundo::validar_portales() {
    for (const auto& [nombre, mapa]: mapas) {
        for (const Portal& portal: mapa.get_portales()) {
            const std::string desc = "el mapa '" + nombre + "' tiene un portal en " +
                                     en_tiles(portal.zona.get_posicion());

            if (portal.zona.get_ancho() <= 0 || portal.zona.get_alto() <= 0) {
                errores.push_back(desc + " sin tamaño (ancho o alto en 0)");
            } else if (!zona_dentro(mapa, portal.zona)) {
                errores.push_back(desc + " que se sale del mapa");
            }

            // La escalera no cambia de mapa, solo sube de nivel: su destino no se usa
            if (portal.es_escalera) {
                continue;
            }
            const Mapa* destino = buscar(portal.mapa_destino.c_str());
            if (destino == nullptr) {
                errores.push_back("el mapa '" + nombre + "' tiene un portal hacia '" +
                                  portal.mapa_destino + "', que no existe en el mundo");
            } else if (!posicion_dentro(*destino, portal.llegada)) {
                errores.push_back(desc + " cuyo punto de llegada " + en_tiles(portal.llegada) +
                                  " queda fuera del mapa '" + portal.mapa_destino + "'");
            }
        }
    }
}

// Sin aparicion, elegir_spawn / get_aparicion(0) lanzan out_of_range y la caverna divide por cero
// al subir de nivel
void ValidadorMundo::validar_apariciones() {
    for (const char* con_aparicion:
         {NOMBRE_MAPA_GRANJA, NOMBRE_MAPA_INTERIOR_CABANA, NOMBRE_MAPA_CAVERNA}) {
        const Mapa* mapa = buscar(con_aparicion);
        if (mapa != nullptr && mapa->cantidad_de_apariciones() == 0) {
            errores.push_back(std::string("el mapa '") + con_aparicion +
                              "' necesita al menos una aparicion");
        }
    }

    for (const auto& [nombre, mapa]: mapas) {
        for (std::size_t i = 0; i < mapa.cantidad_de_apariciones(); ++i) {
            const Posicion aparicion = mapa.get_aparicion(i);
            if (!posicion_dentro(mapa, aparicion)) {
                errores.push_back("el mapa '" + nombre +
                                  "' tiene una aparicion fuera del mapa en " + en_tiles(aparicion));
            }
        }
    }
}

// Cada jugador duerme en su propia cama
void ValidadorMundo::validar_camas() {
    const Mapa* cabana = buscar(NOMBRE_MAPA_INTERIOR_CABANA);
    if (cabana == nullptr) {
        return;
    }
    const std::size_t camas = cabana->get_spawns_camas().size();
    if (camas < camas_minimas) {
        errores.push_back("la cabana tiene " + std::to_string(camas) +
                          " camas y la partida admite hasta " + std::to_string(camas_minimas) +
                          " jugadores");
    }
}

// Los comerciantes y los sets pueden estar en cualquier mapa del mundo, pero tienen que estar
void ValidadorMundo::validar_npcs() {
    for (const NpcRequerido& requerido: NPCS_REQUERIDOS) {
        const bool esta =
                std::any_of(mapas.begin(), mapas.end(), [&requerido](const auto& entrada) {
                    const auto& npcs = entrada.second.get_spawns_npcs();
                    return std::any_of(npcs.begin(), npcs.end(), [&requerido](const SpawnNpc& npc) {
                        return npc.tipo == requerido.tipo;
                    });
                });
        if (!esta) {
            errores.push_back(std::string("falta el comerciante '") + requerido.nombre + "'");
        }
    }
}

// El juego termina al completar todos los sets: si falta uno, no se puede ganar
void ValidadorMundo::validar_sets() {
    for (const SetRequerido& requerido: SETS_REQUERIDOS) {
        const bool esta =
                std::any_of(mapas.begin(), mapas.end(), [&requerido](const auto& entrada) {
                    const auto& sets = entrada.second.get_spawns_sets();
                    return std::any_of(sets.begin(), sets.end(),
                                       [&requerido](const SpawnSetComunitario& set) {
                                           return set.id_set == requerido.id;
                                       });
                });
        if (!esta) {
            errores.push_back(std::string("falta el set comunitario '") + requerido.nombre + "'");
        }
    }
}

// La escalera sube de nivel y el resto de los portales sacan de la caverna
void ValidadorMundo::validar_caverna() {
    const Mapa* caverna = buscar(NOMBRE_MAPA_CAVERNA);
    if (caverna == nullptr) {
        return;
    }
    const auto& portales = caverna->get_portales();
    const bool hay_escalera = std::any_of(portales.begin(), portales.end(),
                                          [](const Portal& portal) { return portal.es_escalera; });
    const bool hay_salida = std::any_of(portales.begin(), portales.end(),
                                        [](const Portal& portal) { return !portal.es_escalera; });
    if (!hay_escalera) {
        errores.push_back(
                "la caverna no tiene escalera para pasar de nivel (portal con escalera = true)");
    }
    if (!hay_salida) {
        errores.push_back("la caverna no tiene un portal de salida");
    }
}

// Todo mapa tiene que poder visitarse caminando desde la granja, que es donde se empieza
void ValidadorMundo::validar_alcanzabilidad() {
    const Mapa* granja = buscar(NOMBRE_MAPA_GRANJA);
    if (granja == nullptr) {
        return;
    }
    std::unordered_set<std::string> visitados{NOMBRE_MAPA_GRANJA};
    std::queue<const Mapa*> pendientes;
    pendientes.push(granja);

    while (!pendientes.empty()) {
        const Mapa* actual = pendientes.front();
        pendientes.pop();
        for (const Portal& portal: actual->get_portales()) {
            const Mapa* destino = buscar(portal.mapa_destino.c_str());
            if (portal.es_escalera || destino == nullptr) {
                continue;
            }
            if (visitados.insert(portal.mapa_destino).second) {
                pendientes.push(destino);
            }
        }
    }

    for (const auto& [nombre, mapa]: mapas) {
        if (visitados.count(nombre) == 0) {
            errores.push_back("el mapa '" + nombre + "' no es alcanzable desde la granja");
        }
    }
}
