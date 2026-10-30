#ifndef GESTOR_MAPAS_H
#define GESTOR_MAPAS_H

#include <string>
#include <unordered_map>
#include "common/common_dtos.h"
#include "mapas/mapa.h"

// Dueño de los mapas del juego. Se carga una vez al arrancar el servidor
class GestorMapas {
private:
    std::unordered_map<std::string, Mapa> mapas;

    void cargar_mapas(const std::string& directorio);

public:
    // Carga todos los .toml del directorio
    explicit GestorMapas(const std::string& directorio);

    GestorMapas(const GestorMapas&) = delete;
    GestorMapas& operator=(const GestorMapas&) = delete;

    // Para el servidor 
    const Mapa& obtener_mapa(const std::string& nombre) const;

    // Para enviar la data al cliente
    MapaDatosDTO obtener_datos_mapa(const std::string& nombre) const;
};

#endif