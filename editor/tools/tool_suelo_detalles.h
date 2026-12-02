#ifndef TOOL_SUELO_DETALLES_H
#define TOOL_SUELO_DETALLES_H

#include "editor/cache_imagenes.h"

#include "tool_suelo.h"

// Pinta tiles de suelo en la capa SUELO_DETALLES (se dibuja encima del suelo).
// Usa la misma paleta de tiles que ToolSuelo.
class ToolSueloDetalles: public ToolSuelo {
public:
    ToolSueloDetalles(QStackedWidget* pila_paneles, CacheImagenes& imagenes);
    ToolSueloDetalles(const ToolSueloDetalles&) = delete;
    ToolSueloDetalles& operator=(const ToolSueloDetalles&) = delete;
};

#endif
