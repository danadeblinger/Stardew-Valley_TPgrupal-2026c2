#ifndef TOOL_SUELO_H
#define TOOL_SUELO_H

#include <cstdint>

#include <QLabel>
#include <QListWidget>

#include "editor/cache_imagenes.h"
#include "tool.h"

class ToolSuelo: public Tool {
private:
    static constexpr int ESCALA_ICONO = 3;

    CacheImagenes& imagenes;
    uint32_t id_tile = ID_SIN_TILE;

    QListWidget* paleta = nullptr;
    QLabel* etiqueta_id = nullptr;
    QLabel* etiqueta_colisiona = nullptr;
    QLabel* etiqueta_plantable = nullptr;
    QMetaObject::Connection conexion_paleta;

    void llenar_paleta();
    void elegir_tile(uint32_t id);

public:
    ToolSuelo(QStackedWidget* pila_paneles, CacheImagenes& imagenes);
    ~ToolSuelo() override;
    ToolSuelo(const ToolSuelo&) = delete;
    ToolSuelo& operator=(const ToolSuelo&) = delete;

    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

#endif
