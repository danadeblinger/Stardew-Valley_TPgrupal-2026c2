#include "persistencia_mundo_mapa.h"

#include <memory>
#include <utility>

#include "server/juego_modelo/mapas/mundo_mapa.h"

void PersistenciaMundoMapa::cargar(MundoMapa& mundo, const DataMapa& datos) const {
    cargar_tiles(mundo, datos.tiles_modificados);
    cargar_items(mundo, datos.items_suelo);
    cargar_cultivos(mundo, datos.cultivos);
    cargar_animales(mundo, datos.animales);
    cargar_cofres(mundo, datos.cofres);
    cargar_camas(mundo, datos.camas);
    cargar_decoraciones(mundo, datos.decoraciones);
}


void PersistenciaMundoMapa::cargar_tiles(MundoMapa& mundo, const std::vector<DataTileModificado>& tiles) const {
    for (const DataTileModificado& tile: tiles) {
        mundo.establecer_suelo_tile(tile.x_tile, tile.y_tile, tile.id_suelo, tile.plantable);
    }
}

void PersistenciaMundoMapa::cargar_items(MundoMapa& mundo,  const std::vector<DataItemSuelo>& items) const {
    for (const DataItemSuelo& item: items) {
        mundo.cargar_item_suelo(item);
    }
}

void PersistenciaMundoMapa::cargar_cultivos(MundoMapa& mundo, const std::vector<DataCultivo>& cultivos) const {
    for (const DataCultivo& data: cultivos) {
        mundo.cargar_cultivo(data);
    }
}

void PersistenciaMundoMapa::cargar_animales(MundoMapa& mundo, const std::vector<DataAnimal>& animales) const {
    for (const DataAnimal& data: animales) {
        mundo.cargar_animal(data);
    }
}

void PersistenciaMundoMapa::cargar_cofres(MundoMapa& mundo, const std::vector<DataCofre>& cofres) const {
    for (const DataCofre& data: cofres) {
        mundo.cargar_cofre(data);
    }
}

void PersistenciaMundoMapa::cargar_camas(MundoMapa& mundo, const std::vector<DataCama>& camas) const {
    for (const DataCama& data: camas) {
        mundo.cargar_cama(data);
    }
}

void PersistenciaMundoMapa::cargar_decoraciones(
        MundoMapa& mundo, const std::vector<DataDecoracion>& decoraciones) const {
    for (const DataDecoracion& data: decoraciones) {
        mundo.cargar_decoracion(data);
    }
}

DataMapa PersistenciaMundoMapa::exportar(const MundoMapa& mundo) const {
    DataMapa datos;
    datos.nombre = mundo.get_nombre();
    datos.tiles_modificados = mundo.get_mapa().obtener_tiles_modificados();
    datos.cultivos = mundo.get_granja().obtener_datos_cultivos();
    datos.animales = mundo.get_granja().obtener_datos_animales();
    datos.cofres = mundo.get_cofres().obtener_datos();
    datos.camas = mundo.get_objetos_fijos().obtener_datos_camas();
    datos.items_suelo = mundo.get_items_suelo().obtener_datos();
    datos.decoraciones = mundo.get_decoraciones().obtener_datos();
    return datos;
}


