#include "persistencia_mundo_mapa.h"

#include <memory>
#include <utility>

#include "mundo_mapa.h"
#include "server/juego_modelo/interactuables/animal.h"
#include "server/juego_modelo/interactuables/cofre.h"
#include "server/juego_modelo/interactuables/cultivo.h"

void PersistenciaMundoMapa::cargar(MundoMapa& mundo, const DataMapa& datos) const {
    cargar_tiles(mundo, datos.tiles_modificados);
    cargar_items(mundo, datos.items_suelo);
    cargar_cultivos(mundo, datos.cultivos);
    cargar_animales(mundo, datos.animales);
    cargar_cofres(mundo, datos.cofres);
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

DataMapa PersistenciaMundoMapa::exportar(const MundoMapa& mundo) const {
    DataMapa datos;
    datos.nombre = mundo.get_nombre();
    datos.tiles_modificados = mundo.get_mapa().obtener_tiles_modificados();

    for (const auto& [id, item]: mundo.get_items_suelo()) {
        const Posicion pos = item.hitbox.get_posicion();
        datos.items_suelo.push_back(DataItemSuelo{item.tipo, item.cantidad, pos.get_x(), pos.get_y()});}

    for (const auto& [id, interactuable]: mundo.get_interactuables()) {
        switch (interactuable->get_tipo()) {
            case TipoInteractuable::CULTIVO: {
                const auto* cultivo = static_cast<const Cultivo*>(interactuable.get());
                datos.cultivos.push_back(cultivo->obtener_data());
                break;
            }
            case TipoInteractuable::ANIMAL: {
                const auto* animal = static_cast<const Animal*>(interactuable.get());
                datos.animales.push_back(animal->obtener_data());
                break;
            }
            case TipoInteractuable::COFRE: {
                const auto* cofre = static_cast<const Cofre*>(interactuable.get());
                datos.cofres.push_back(cofre->obtener_data());
                break;
            }
            default:
                break;
        }
    }

    return datos;
}