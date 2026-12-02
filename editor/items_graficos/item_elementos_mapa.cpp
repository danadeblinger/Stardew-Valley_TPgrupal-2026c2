#include "item_elementos_mapa.h"

#include <QFont>
#include <QPainter>
#include <QPen>
#include <string>

#include "common/common_constantes.h"

namespace {
const QColor COLOR_BORDE(20, 20, 20);

QString inicial(const std::string& texto) {
    if (texto.empty()) {
        return QString();
    }
    return QString(QChar(texto.front())).toUpper();
}

QColor color_mineral(const std::string& tipo) {
    if (tipo == "carbon")
        return QColor(60, 60, 60, 220);
    if (tipo == "lapislazuli")
        return QColor(50, 80, 220, 220);
    if (tipo == "plata")
        return QColor(190, 190, 200, 220);
    return QColor(235, 190, 30, 220);  // oro
}
}  // namespace

ItemElementosMapa::ItemElementosMapa(): QGraphicsItem() { this->setZValue(10); }

void ItemElementosMapa::setear_mapa(const Mapa* nuevo_mapa) {
    this->mapa = nuevo_mapa;
    this->cambiar_tamanio();
}

void ItemElementosMapa::cambiar_tamanio() {
    if (this->mapa == nullptr)
        return;
    this->prepareGeometryChange();
    this->ancho = this->mapa->ancho;
    this->alto = this->mapa->alto;
}

QRectF ItemElementosMapa::boundingRect() const {
    if (this->mapa == nullptr) {
        return QRectF();
    }
    return QRectF(0, 0, this->ancho * TAMANIO_TILE, this->alto * TAMANIO_TILE);
}

void ItemElementosMapa::dibujar_marcador(QPainter* pintor, int x, int y, int ancho_tiles,
                                         int alto_tiles, const QColor& relleno, const QColor& borde,
                                         const QString& texto) {
    const QRectF rect(x * TAMANIO_TILE, y * TAMANIO_TILE, ancho_tiles * TAMANIO_TILE,
                      alto_tiles * TAMANIO_TILE);
    pintor->setPen(QPen(borde, 1));
    pintor->setBrush(relleno);
    pintor->drawRect(rect.adjusted(0.5, 0.5, -0.5, -0.5));

    pintor->setPen(Qt::white);
    QFont fuente = pintor->font();
    fuente.setPixelSize(TAMANIO_TILE - 5);
    fuente.setBold(true);
    pintor->setFont(fuente);
    pintor->drawText(rect, Qt::AlignCenter, texto);
}

void ItemElementosMapa::paint(QPainter* pintor, const QStyleOptionGraphicsItem*, QWidget*) {
    if (this->mapa == nullptr) {
        return;
    }
    pintor->setClipRect(this->boundingRect());
    const Mapa& m = *this->mapa;

    for (const SetComunitario& s: m.sets_comunitarios) {
        dibujar_marcador(pintor, s.x, s.y, s.ancho, s.alto, QColor(230, 200, 40, 110),
                         QColor(230, 200, 40), QString::fromStdString(s.set).left(3));
    }
    for (const Cama& c: m.camas) {
        dibujar_marcador(pintor, c.x, c.y, c.ancho, c.alto, QColor(240, 120, 180, 120),
                         QColor(240, 120, 180), "Z");
    }
    for (const Portal& p: m.portales) {
        dibujar_marcador(pintor, p.x, p.y, p.ancho, p.alto, QColor(150, 60, 220, 120),
                         QColor(180, 90, 255), p.escalera ? "E>" : ">");
        pintor->setPen(Qt::white);
        QFont fuente = pintor->font();
        fuente.setPixelSize(6);
        pintor->setFont(fuente);
        pintor->drawText(QPointF(p.x * TAMANIO_TILE + 1, p.y * TAMANIO_TILE + 6),
                         QString::fromStdString(p.destino));
    }
    for (const Mineral& mi: m.minerales) {
        dibujar_marcador(pintor, mi.x, mi.y, 1, 1, color_mineral(mi.tipo), COLOR_BORDE,
                         inicial(mi.tipo));
    }
    for (const Trampa& t: m.trampas) {
        dibujar_marcador(pintor, t.x, t.y, 1, 1, QColor(230, 120, 20, 220), COLOR_BORDE,
                         t.tipo == "pinches" ? "P" : "L");
    }
    for (const CofreOro& c: m.cofres_oro) {
        dibujar_marcador(pintor, c.x, c.y, 1, 1, QColor(190, 140, 20, 230), COLOR_BORDE, "$");
    }
    for (const NPC& n: m.npcs) {
        dibujar_marcador(pintor, n.x, n.y, 1, 1, QColor(30, 160, 190, 230), COLOR_BORDE,
                         inicial(n.tipo));
    }
    for (const Enemigo& e: m.enemigos) {
        const QColor llama = (e.llama == "verde") ? QColor(60, 220, 90) : QColor(80, 140, 255);
        if (e.pareja.has_value()) {
            pintor->setPen(QPen(llama, 1, Qt::DashLine));
            pintor->drawLine(QPointF((e.x + 0.5) * TAMANIO_TILE, (e.y + 0.5) * TAMANIO_TILE),
                             QPointF((e.pareja->first + 0.5) * TAMANIO_TILE,
                                     (e.pareja->second + 0.5) * TAMANIO_TILE));
            dibujar_marcador(pintor, e.pareja->first, e.pareja->second, 1, 1,
                             QColor(150, 20, 20, 160), llama, "v");
        }
        dibujar_marcador(pintor, e.x, e.y, 1, 1, QColor(200, 30, 30, 230), llama, inicial(e.tipo));
    }
    for (const Aparicion& a: m.apariciones) {
        dibujar_marcador(pintor, a.x, a.y, 1, 1, QColor(30, 180, 60, 230), COLOR_BORDE, "S");
    }
}
