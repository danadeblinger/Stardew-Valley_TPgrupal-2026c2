#ifndef GESTOR_MAPAS_H
#define GESTOR_MAPAS_H

#include <string>
#include <unordered_map>

#include "common/catalogo_tiles.h"
#include "common/common_dtos.h"
#include "server/juego_modelo/mapas/estructura/mapa.h"
// Dueño de los mapas del juego. Se carga una vez al arrancar el servidor
class GestorMapas {
private:
    std::string nombre_mundo;
    std::unordered_map<std::string, Mapa> mapas;

    void cargar_mapas(const std::string& directorio);

public:
    // Carga todos los .toml del directorio
    explicit GestorMapas(const std::string& directorio);

    GestorMapas(const GestorMapas&) = delete;
    GestorMapas& operator=(const GestorMapas&) = delete;


    // Nombre del mundo: el de la carpeta de la que se cargaron los mapas
    const std::string& get_nombre_mundo() const;

    const std::unordered_map<std::string, Mapa>& get_mapas() const;
};


#endif
