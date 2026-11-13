#ifndef GESTOR_MAPAS_H
#define GESTOR_MAPAS_H

#include <string>
#include <unordered_map>

#include "common/common_dtos.h"
#include "mapas/mapa.h"

#include "common/catalogo_tiles.h"
// Dueño de los mapas del juego. Se carga una vez al arrancar el servidor
class GestorMapas {
private:
    std::unordered_map<std::string, Mapa> mapas;
    const CatalogoTiles& catalogo;

    void cargar_mapas(const std::string& directorio);

public:
    // Carga todos los .toml del directorio
    GestorMapas(const std::string& directorio, const CatalogoTiles& catalogo);

    GestorMapas(const GestorMapas&) = delete;
    GestorMapas& operator=(const GestorMapas&) = delete;

    const Mapa& obtener_mapa(const std::string& nombre) const;

    const std::unordered_map<std::string, Mapa>& get_mapas() const;
};


#endif
