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
    for (const DataTileModificado& tile : tiles) {
        mundo.mapa.establecer_suelo(tile.x_tile, tile.y_tile, tile.id_suelo, tile.plantable);
    }
}

void PersistenciaMundoMapa::cargar_items(MundoMapa& mundo, const std::vector<DataItemSuelo>& items) const {
    for (const DataItemSuelo& item : items) {
        const Hitbox hitbox(Posicion(item.x, item.y), LADO_HITBOX_ITEM, LADO_HITBOX_ITEM);
        mundo.items_en_suelo.emplace( mundo.id_item, ItemSuelo{mundo.id_item, item.tipo, item.cantidad, hitbox}
        );
        ++mundo.id_item;
    }
}

void PersistenciaMundoMapa::cargar_cultivos(MundoMapa& mundo,  const std::vector<DataCultivo>& cultivos) const {
    for (const DataCultivo& data : cultivos) {
        const Hitbox hitbox(Posicion(data.x, data.y), TAMANIO_TILE,TAMANIO_TILE);
        auto cultivo = std::make_unique<Cultivo>(mundo.id_cultivo,  hitbox, data.fruto,  data.dias_crecimiento, data.riegos_requeridos, data.tolera_riego, data.recosechable, data.dias_recosecha);
        cultivo->cargar_data(data);
        mundo.interactuables.emplace(mundo.id_cultivo, std::move(cultivo));
        ++mundo.id_cultivo;
    }
}

void PersistenciaMundoMapa::cargar_animales(MundoMapa& mundo,
                                            const std::vector<DataAnimal>& animales) const {
    for (const DataAnimal& data : animales) {
        const Hitbox hitbox(Posicion(data.x, data.y), TAMANIO_TILE, TAMANIO_TILE);
        auto animal = std::make_unique<Animal>(mundo.id_animal, data.tipo, hitbox);
        animal->cargar_data(data);
        mundo.interactuables.emplace(mundo.id_animal, std::move(animal));
        ++mundo.id_animal;
    }
}

void PersistenciaMundoMapa::cargar_cofres(MundoMapa& mundo,
                                          const std::vector<DataCofre>& cofres) const {
    const float tamanio = static_cast<float>(TAMANIO_TILE);
    for (const DataCofre& data : cofres) {
        const Hitbox hitbox(Posicion(data.x, data.y), tamanio, tamanio);
        auto cofre = std::make_unique<Cofre>(mundo.id_cofre, hitbox, data.duenio);
        cofre->cargar_data(data);
        mundo.interactuables.emplace(mundo.id_cofre, std::move(cofre));
        ++mundo.id_cofre;
    }
}

DataMapa PersistenciaMundoMapa::exportar(const MundoMapa& mundo) const {
    DataMapa datos;
    datos.nombre = mundo.nombre;
    datos.tiles_modificados = mundo.mapa.obtener_tiles_modificados();

    for (const auto& [id, item] : mundo.items_en_suelo) {
        const Posicion pos = item.hitbox.get_posicion();
        datos.items_suelo.push_back(DataItemSuelo{  item.tipo,item.cantidad,pos.get_x(), pos.get_y()
        });
    }

    for (const auto& [id, interactuable] : mundo.interactuables) {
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