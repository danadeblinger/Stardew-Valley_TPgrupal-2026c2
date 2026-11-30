#ifndef TOOL_SUELO_DETALLES_H
#define TOOL_SUELO_DETALLES_H

#include "tool.h"

class ToolSueloDetalles: public Tool {
private:

public:
    ToolSueloDetalles();
    ToolSueloDetalles(const ToolSueloDetalles&) = delete;
    ToolSueloDetalles& operator=(const ToolSueloDetalles&) = delete;

    void accion_principal(int x, int y, MapaModelo& modelo) override;
    void accion_secundaria(int x, int y, MapaModelo& modelo) override;
};

#endif
