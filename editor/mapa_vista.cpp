#include "mapa_vista.h"

#include <QMouseEvent>
#include <QPainter>
#include <algorithm>
#include <cmath>

#include "common/common_constantes.h"

MapaVista::MapaVista(QGraphicsScene* escena_mapa, QGraphicsView* vista_mapa,
                     CacheImagenes& imagenes):
        QObject(nullptr), escena_mapa(escena_mapa), vista_mapa(vista_mapa), imagenes(imagenes) {
    // para no arruinar el pixel art
    this->vista_mapa->setRenderHint(QPainter::Antialiasing, false);
    this->vista_mapa->setRenderHint(QPainter::SmoothPixmapTransform, false);

    this->vista_mapa->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    this->vista_mapa->setDragMode(QGraphicsView::NoDrag);

    this->vista_mapa->viewport()->installEventFilter(this);

    this->capas = new ItemCapasMapa(this->imagenes);
    this->escena_mapa->addItem(this->capas);

    this->elementos = new ItemElementosMapa();
    this->escena_mapa->addItem(this->elementos);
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
    const bool es_clic =
            objeto == this->vista_mapa->viewport() && evento->type() == QEvent::MouseButtonPress;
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
    if (this->al_modificar) {
        this->al_modificar();
    }
    return true;
}

void MapaVista::setear_nuevo_mapa(Mapa& mapa) {
    this->mapa = &mapa;
    this->capas->setear_mapa(&mapa);
    this->elementos->setear_mapa(&mapa);
    this->escena_mapa->setSceneRect(0, 0, mapa.ancho * TAMANIO_TILE, mapa.alto * TAMANIO_TILE);
    refresco_completo();
}

void MapaVista::notificar_cambio_tamanio_mapa() {
    if (this->mapa == nullptr)
        return;
    this->capas->cambiar_tamanio();
    this->elementos->cambiar_tamanio();
    this->escena_mapa->setSceneRect(0, 0, this->mapa->ancho * TAMANIO_TILE,
                                    this->mapa->alto * TAMANIO_TILE);
    refresco_completo();
}

void MapaVista::setear_tool(Tool* tool) { this->tool_actual = tool; }

void MapaVista::refrescar_tile(int x, int y) {
    this->capas->refrescar_tile(x, y);
    this->elementos->update();  // los elementos pueden ocupar varios tiles
}

void MapaVista::refresco_completo() {
    this->capas->update();
    this->elementos->update();
}

void MapaVista::aplicar_zoom(double factor) {
    const double escala_actual = this->vista_mapa->transform().m11();
    double escala_nueva = std::clamp(escala_actual * factor, this->MIN_ZOOM, this->MAX_ZOOM);

    const double factor_ajustado = escala_nueva / escala_actual;
    this->vista_mapa->scale(factor_ajustado, factor_ajustado);
}

void MapaVista::acercar() { aplicar_zoom(FACTOR_ZOOM); }

void MapaVista::alejar() { aplicar_zoom(1.0 / FACTOR_ZOOM); }

void MapaVista::resetear_zoom() { this->vista_mapa->resetTransform(); }
