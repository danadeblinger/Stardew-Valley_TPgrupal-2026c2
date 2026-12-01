#include "mapa_vista.h"

#include <cmath>

#include <QMouseEvent>
#include <QPainter>

#include "common/common_constantes.h"

MapaVista::MapaVista(QGraphicsScene* escena_mapa, QGraphicsView* vista_mapa):
    QObject(nullptr),
    escena_mapa(escena_mapa),
    vista_mapa(vista_mapa)
{
    //para no arruinar el pixel art
    this->vista_mapa->setRenderHint(QPainter::Antialiasing, false);
    this->vista_mapa->setRenderHint(QPainter::SmoothPixmapTransform, false);

    this->vista_mapa->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    this->vista_mapa->setDragMode(QGraphicsView::NoDrag);

    this->vista_mapa->viewport()->installEventFilter(this);
}

std::optional<QPoint> MapaVista::tile_en(const QPoint& pos_vista) const {
    if (this->mapa == nullptr) {
        return std::nullopt;
    }
    const QPointF pos_escena = this->vista_mapa->mapToScene(pos_vista);

    const int x = static_cast<int>(std::floor(pos_escena.x() / TAMANIO_TILE));
    const int y = static_cast<int>(std::floor(pos_escena.y() / TAMANIO_TILE));

    if (!(0 <= x && x < this->mapa->ancho && 0 <= y && y < this->mapa->alto)) {
        return std::nullopt;
    }
    return QPoint(x, y);
}

bool MapaVista::eventFilter(QObject* objeto, QEvent* evento) {
    const bool es_clic = objeto == this->vista_mapa->viewport() &&
                         evento->type() == QEvent::MouseButtonPress;
    if (!es_clic) {
        return QObject::eventFilter(objeto, evento);
    }
    if (this->mapa == nullptr || this->tool_actual == nullptr) {
        return false;
    }

    const QMouseEvent* clic = static_cast<QMouseEvent*>(evento);
    const std::optional<QPoint> tile = tile_en(clic->pos());
    if (!tile.has_value()) {
        return false;
    }

    if (clic->button() == Qt::LeftButton) {
        this->tool_actual->accion_principal(tile->x(), tile->y(), *this->mapa);
    } else if (clic->button() == Qt::RightButton) {
        this->tool_actual->accion_secundaria(tile->x(), tile->y(), *this->mapa);
    } else {
        return false;
    }

    refrescar_tile(tile->x(), tile->y());
    return true;
}

void MapaVista::setear_nuevo_mapa(Mapa& mapa) {
    this->mapa = &mapa;
    this->escena_mapa->setSceneRect(0, 0, mapa.ancho * TAMANIO_TILE, mapa.alto * TAMANIO_TILE);
    refresco_completo();
}

void MapaVista::setear_tool(Tool* tool) {
    this->tool_actual = tool;
}

void MapaVista::refrescar_tile(int, int) {
    //TODO
}

void MapaVista::refresco_completo() {
    //TODO
}