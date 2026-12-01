#ifndef MAPA_VISTA_H
#define MAPA_VISTA_H

#include <optional>

#include <QPoint>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QObject>

#include "definiciones_de_mapa.h"
#include "editor/tools/tool.h"

class MapaVista: public QObject {
private:
    QGraphicsScene* escena_mapa;
    QGraphicsView* vista_mapa;
    Mapa* mapa = nullptr;
    Tool* tool_actual = nullptr;

    std::optional<QPoint> tile_en(const QPoint& pos_viewport) const;
public:
    MapaVista(QGraphicsScene* escena_mapa, QGraphicsView* vista_mapa);
    MapaVista(const MapaVista&) = delete;
    MapaVista& operator=(const MapaVista&) = delete;

    bool eventFilter(QObject* objeto, QEvent* evento) override;

    void setear_nuevo_mapa(Mapa& mapa);
    void setear_tool(Tool* tool);

    void refrescar_tile(int x, int y);
    void refresco_completo();
};

#endif
