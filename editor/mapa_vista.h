#ifndef MAPA_VISTA_H
#define MAPA_VISTA_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QObject>
#include <QPoint>
#include <functional>
#include <utility>
#include <optional>

#include "editor/items_graficos/item_capas_mapa.h"
#include "editor/items_graficos/item_elementos_mapa.h"
#include "editor/tools/tool.h"

#include "cache_imagenes.h"
#include "definiciones_de_mapa.h"

class MapaVista: public QObject {
private:
    static constexpr double FACTOR_ZOOM = 1.25;
    static constexpr double MIN_ZOOM = 0.25;
    static constexpr double MAX_ZOOM = 4.0;

    QGraphicsScene* escena_mapa;
    QGraphicsView* vista_mapa;
    Mapa* mapa = nullptr;
    Tool* tool_actual = nullptr;
    std::function<void()> al_modificar;

    CacheImagenes& imagenes;
    ItemCapasMapa* capas = nullptr;
    ItemElementosMapa* elementos = nullptr;

    std::optional<QPoint> tile_en(const QPoint& pos_viewport) const;
    void aplicar_zoom(double factor);

public:
    MapaVista(QGraphicsScene* escena_mapa, QGraphicsView* vista_mapa, CacheImagenes& imagenes);
    MapaVista(const MapaVista&) = delete;
    MapaVista& operator=(const MapaVista&) = delete;

    bool eventFilter(QObject* objeto, QEvent* evento) override;

    void setear_nuevo_mapa(Mapa& mapa);
    void notificar_cambio_tamanio_mapa();
    void setear_tool(Tool* tool);
    // Se llama despues de cada clic que usa una herramienta sobre el mapa
    void set_al_modificar(std::function<void()> funcion) { al_modificar = std::move(funcion); }

    void refrescar_tile(int x, int y);
    void refresco_completo();

    void acercar();
    void alejar();
    void resetear_zoom();
};

#endif
