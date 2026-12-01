#include "item_capas_mapa.h"

#include <algorithm>

#include <QPainter>
#include <QStyleOptionGraphicsItem>

#include "common/common_constantes.h"

ItemCapasMapa::ItemCapasMapa(CacheImagenes& imagenes):
    QGraphicsItem(),
    imagenes(imagenes)
{
    this->setFlag(QGraphicsItem::ItemUsesExtendedStyleOption);
}

void ItemCapasMapa::setear_mapa(const Mapa* nuevo_mapa) {
    this->mapa = nuevo_mapa;
    this->cambiar_tamanio();
}

void ItemCapasMapa::cambiar_tamanio() {
    if (this->mapa == nullptr) return;
    this->prepareGeometryChange();
    this->ancho = this->mapa->ancho;
    this->alto = this->mapa->alto;
}

QRectF ItemCapasMapa::boundingRect() const {
    if (this->mapa == nullptr) {
        return QRectF();
    }
    return QRectF(0, 0, this->ancho * TAMANIO_TILE, this->alto * TAMANIO_TILE);
}

void ItemCapasMapa::refrescar_tile(int x, int y) {
    const int lado = 2 * MARGEN_DECORACION + 1;
    this->update(QRectF((x - MARGEN_DECORACION) * TAMANIO_TILE,
                        (y - MARGEN_DECORACION) * TAMANIO_TILE,
                        lado * TAMANIO_TILE, lado * TAMANIO_TILE));
}

void ItemCapasMapa::paint(QPainter* pintor, const QStyleOptionGraphicsItem* opcion, QWidget*) {
    if (this->mapa == nullptr) {
        return;
    }
    pintor->setClipRect(this->boundingRect());

    const QRectF zona = opcion->exposedRect;
    const int izquierda = std::max(0, static_cast<int>(std::floor(zona.left() / TAMANIO_TILE)));
    const int arriba = std::max(0, static_cast<int>(std::floor(zona.top() / TAMANIO_TILE)));
    const int derecha = std::min(this->ancho,
                                 static_cast<int>(std::ceil(zona.right() / TAMANIO_TILE)));
    const int abajo = std::min(this->alto,
                               static_cast<int>(std::ceil(zona.bottom() / TAMANIO_TILE)));
    const QRect tiles_visibles(izquierda, arriba, derecha - izquierda, abajo - arriba);

    dibujar_suelos(pintor, tiles_visibles);
    dibujar_decoraciones(pintor, Capa::DECORACION_AMBIENTE, tiles_visibles);
    dibujar_decoraciones(pintor, Capa::TECHO, tiles_visibles);
}

void ItemCapasMapa::dibujar_suelos(QPainter* pintor, const QRect& tiles_visibles) {
    for (int fila = tiles_visibles.top(); fila <= tiles_visibles.bottom(); ++fila) {
        for (int columna = tiles_visibles.left(); columna <= tiles_visibles.right(); ++columna) {
            for (const Capa capa: {Capa::SUELO, Capa::SUELO_DETALLES}) {
                const uint32_t id = static_cast<uint32_t>(
                        this->mapa->tiles.at(static_cast<int>(capa)).at(fila).at(columna));
                const QPixmap* imagen = this->imagenes.suelo(id);
                if (imagen != nullptr) {
                    pintor->drawPixmap(columna * TAMANIO_TILE, fila * TAMANIO_TILE,
                                       TAMANIO_TILE, TAMANIO_TILE, *imagen);
                }
            }
        }
    }
}

void ItemCapasMapa::dibujar_decoraciones(
    QPainter* pintor, Capa capa, const QRect& tiles_visibles)
{
    const QRect limites(0, 0, this->ancho, this->alto);
    const QRect a_recorrer = tiles_visibles.adjusted(-MARGEN_DECORACION, -MARGEN_DECORACION,
                                                     MARGEN_DECORACION, MARGEN_DECORACION)
                                     .intersected(limites);
    const matriz& ids = this->mapa->tiles.at(static_cast<int>(capa));

    for (int fila = a_recorrer.top(); fila <= a_recorrer.bottom(); ++fila) {
        for (int columna = a_recorrer.left(); columna <= a_recorrer.right(); ++columna) {
            const uint32_t id = static_cast<uint32_t>(ids.at(fila).at(columna));
            if (id == ID_SIN_TILE) {
                continue;
            }
            const QPixmap* imagen = this->imagenes.decoracion(id);
            const InfoTile* info = this->imagenes.info_decoracion(id);

            QRectF destino(columna * TAMANIO_TILE, fila * TAMANIO_TILE, TAMANIO_TILE, TAMANIO_TILE);
            if (info != nullptr) {
                destino = QRectF((columna + info->offset_x) * TAMANIO_TILE,
                                 (fila + info->offset_y) * TAMANIO_TILE,
                                 info->ancho_tile * TAMANIO_TILE, info->alto_tile * TAMANIO_TILE);
            }
            pintor->drawPixmap(destino, *imagen, QRectF(imagen->rect()));
        }
    }
}
