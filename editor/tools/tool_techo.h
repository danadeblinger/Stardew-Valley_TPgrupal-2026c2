#ifndef TOOL_TECHO_H
#define TOOL_TECHO_H

#include "editor/cache_imagenes.h"

#include "tool_decoracion_ambiente.h"

// Igual que ToolDecoracionAmbiente pero sobre la capa TECHO (se dibuja encima de todo).
// Usa el mismo catalogo de decoraciones.
class ToolTecho: public ToolDecoracionAmbiente {
public:
    ToolTecho(QStackedWidget* pila_paneles, CacheImagenes& imagenes);
    ToolTecho(const ToolTecho&) = delete;
    ToolTecho& operator=(const ToolTecho&) = delete;
};

#endif
