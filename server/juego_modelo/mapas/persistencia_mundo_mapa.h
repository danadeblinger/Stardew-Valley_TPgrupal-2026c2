#ifndef PERSISTENCIA_MUNDO_MAPA_H
#define PERSISTENCIA_MUNDO_MAPA_H

#include "server/persistencia/datos_persistencia.h"

class MundoMapa;

class PersistenciaMundoMapa {
private:
    void cargar_tiles(MundoMapa& mundo, const std::vector<DataTileModificado>& tiles) const;
    void cargar_items(MundoMapa& mundo, const std::vector<DataItemSuelo>& items) const;
    void cargar_cultivos(MundoMapa& mundo, const std::vector<DataCultivo>& cultivos) const;
    void cargar_animales(MundoMapa& mundo, const std::vector<DataAnimal>& animales) const;
    void cargar_cofres(MundoMapa& mundo, const std::vector<DataCofre>& cofres) const;

public:
    PersistenciaMundoMapa();

    void cargar(MundoMapa& mundo, const DataMapa& datos) const;
    DataMapa exportar(const MundoMapa& mundo) const;
};
#endif