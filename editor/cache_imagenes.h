#ifndef CACHE_IMAGENES_H
#define CACHE_IMAGENES_H

#include <QPixmap>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/catalogo_tiles.h"

// Carga los sprites estaticos bajo demanda y almacena los que ya tiene
class CacheImagenes {
private:
    CatalogoTiles catalogo;
    std::unordered_map<std::string, QPixmap> pixmaps;
    QPixmap faltante;  // se dibuja cuando falta un archivo o el id no existe

    const QPixmap& obtener(const std::string& ruta);

public:
    CacheImagenes();
    CacheImagenes(const CacheImagenes&) = delete;
    CacheImagenes& operator=(const CacheImagenes&) = delete;

    // Devuelven nullptr si el id es ID_SIN_TILE
    const QPixmap* suelo(uint32_t id);
    const QPixmap* decoracion(uint32_t id);

    // Cuantos tiles mide y cuanto se desplaza una decoracion. nullptr si el id no existe
    const InfoTile* info_decoracion(uint32_t id) const;

    std::vector<uint32_t> ids_suelos() const;
    std::vector<uint32_t> ids_decoraciones() const;
    const InfoTile* info_suelo(uint32_t id) const;
};

#endif
