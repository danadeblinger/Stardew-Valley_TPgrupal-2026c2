#ifndef TOOL_DECORACION_AMBIENTE_H
#define TOOL_DECORACION_AMBIENTE_H

#include <QLabel>
#include <QListWidget>
#include <QPoint>
#include <cstdint>
#include <optional>

#include "editor/cache_imagenes.h"

#include "tool.h"

// Coloca decoraciones en la capa DECORACION_AMBIENTE.
// Clic izquierdo: pone la decoracion elegida con su ancla en el tile clickeado.
// Clic derecho: saca la decoracion que cubre el tile clickeado (la que se ve arriba),
// aunque el clic no sea justo sobre su ancla.
class ToolDecoracionAmbiente: public Tool {
private:
    static constexpr int LADO_ICONO = 64;
    // Una decoracion puede ocupar tiles lejos de su ancla (la mas grande mide 19x11)
    static constexpr int MARGEN_BUSQUEDA = 20;

    CacheImagenes& imagenes;
    Capa capa;
    uint32_t id_decoracion = ID_SIN_TILE;

    QListWidget* paleta = nullptr;
    QLabel* etiqueta_id = nullptr;
    QLabel* etiqueta_nombre = nullptr;
    QLabel* etiqueta_tamanio = nullptr;
    QLabel* etiqueta_colisiona = nullptr;
    QMetaObject::Connection conexion_paleta;

    void llenar_paleta();
    void elegir_decoracion(uint32_t id);

    static bool cubre(const InfoTile* info, int ancla_x, int ancla_y, int x, int y);
    std::optional<QPoint> buscar_ancla(const Mapa& mapa, int x, int y) const;

protected:
    // Para la tool que usa la misma paleta en otra capa (ej: techo)
    ToolDecoracionAmbiente(QStackedWidget* pila_paneles, CacheImagenes& imagenes, Capa capa);

public:
    ToolDecoracionAmbiente(QStackedWidget* pila_paneles, CacheImagenes& imagenes);
    ~ToolDecoracionAmbiente() override;
    ToolDecoracionAmbiente(const ToolDecoracionAmbiente&) = delete;
    ToolDecoracionAmbiente& operator=(const ToolDecoracionAmbiente&) = delete;

    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

#endif
