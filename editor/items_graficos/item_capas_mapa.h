#ifndef ITEM_CAPAS_MAPA_H
#define ITEM_CAPAS_MAPA_H

#include <QGraphicsItem>
#include <QRect>

#include "editor/cache_imagenes.h"
#include "editor/definiciones_de_mapa.h"

// Item que cubre todo el mapa (posicion (0, 0) de la escena) y dibuja sus 4 capas de tiles.
class ItemCapasMapa: public QGraphicsItem {
private:
    // Una decoracion puede ocupar tiles lejos de su ancla (la mas grande mide 19x11)
    static constexpr int MARGEN_DECORACION = 20;

    CacheImagenes& imagenes;
    const Mapa* mapa = nullptr;
    int ancho = 0;
    int alto = 0;

    void dibujar_suelos(QPainter* pintor, const QRect& tiles_visibles);
    void dibujar_decoraciones(QPainter* pintor, Capa capa, const QRect& tiles_visibles);

public:
    explicit ItemCapasMapa(CacheImagenes& imagenes);
    ItemCapasMapa(const ItemCapasMapa&) = delete;
    ItemCapasMapa& operator=(const ItemCapasMapa&) = delete;

    void setear_mapa(const Mapa* nuevo_mapa);
    // cuando el mapa cambia de tamanio el item no lo hace con el por cosas de qt
    // se le avisa, usa el tamaño que figure en el mapa
    void cambiar_tamanio();
    void refrescar_tile(int x, int y);

    QRectF boundingRect() const override;
    void paint(QPainter* pintor, const QStyleOptionGraphicsItem* opcion, QWidget*) override;
};

#endif
