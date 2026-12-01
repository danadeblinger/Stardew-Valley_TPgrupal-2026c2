#include "cache_imagenes.h"

#include <stdexcept>
#include <utility>

#include "common/common_constantes.h"

CacheImagenes::CacheImagenes():
    catalogo(),
    pixmaps(),
    faltante(TAMANIO_TILE, TAMANIO_TILE)
{
    this->faltante.fill(Qt::magenta);
}

const QPixmap& CacheImagenes::obtener(const std::string& ruta) {
    const auto it = this->pixmaps.find(ruta);
    if (it != this->pixmaps.end()) {
        return it->second;
    }
    QPixmap imagen(QString::fromStdString(ruta));
    if (imagen.isNull()) {
        imagen = this->faltante;
    }
    return this->pixmaps.emplace(ruta, std::move(imagen)).first->second;
}

const QPixmap* CacheImagenes::suelo(uint32_t id) {
    if (id == ID_SIN_TILE) {
        return nullptr;
    }
    try {
        return &obtener(this->catalogo.get_suelo(id).imagen);
    } catch (const std::out_of_range&) {
        return &this->faltante;
    }
}

const QPixmap* CacheImagenes::decoracion(uint32_t id) {
    if (id == ID_SIN_TILE) {
        return nullptr;
    }
    try {
        return &obtener(this->catalogo.get_decoracion(id).imagen);
    } catch (const std::out_of_range&) {
        return &this->faltante;
    }
}

const InfoTile* CacheImagenes::info_decoracion(uint32_t id) const {
    try {
        return &this->catalogo.get_decoracion(id);
    } catch (const std::out_of_range&) {
        return nullptr;
    }
}

std::vector<uint32_t> CacheImagenes::ids_suelos() const {
    return this->catalogo.get_ids_suelos();
}

std::vector<uint32_t> CacheImagenes::ids_decoraciones() const {
    return this->catalogo.get_ids_decoraciones();
}

const InfoTile* CacheImagenes::info_suelo(uint32_t id) const {
    try {
        return &this->catalogo.get_suelo(id);
    } catch (const std::out_of_range&) {
        return nullptr;
    }
}
