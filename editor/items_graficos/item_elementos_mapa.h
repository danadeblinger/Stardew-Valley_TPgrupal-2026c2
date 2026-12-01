#ifndef ITEM_ELEMENTOS_MAPA_H
#define ITEM_ELEMENTOS_MAPA_H

#include <QGraphicsItem>
#include <QString>

#include "editor/definiciones_de_mapa.h"

// Item que cubre todo el mapa y dibuja encima de las capas los elementos de juego:
// apariciones, portales, enemigos, trampas, cofres, minerales, npcs, camas y sets comunitarios.
// Son marcadores simples (rectangulo de color + letra), no los sprites reales del juego.
class ItemElementosMapa: public QGraphicsItem {
private:
    const Mapa* mapa = nullptr;
    int ancho = 0;
    int alto = 0;

    static void dibujar_marcador(QPainter* pintor, int x, int y, int ancho_tiles, int alto_tiles,
                                 const QColor& relleno, const QColor& borde,
                                 const QString& texto);

public:
    ItemElementosMapa();
    ItemElementosMapa(const ItemElementosMapa&) = delete;
    ItemElementosMapa& operator=(const ItemElementosMapa&) = delete;

    void setear_mapa(const Mapa* nuevo_mapa);
    void cambiar_tamanio();

    QRectF boundingRect() const override;
    void paint(QPainter* pintor, const QStyleOptionGraphicsItem* opcion, QWidget*) override;
};

#endif
