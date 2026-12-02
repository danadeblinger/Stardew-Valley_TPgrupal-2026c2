#include "tool_techo.h"

ToolTecho::ToolTecho(QStackedWidget* pila_paneles, CacheImagenes& imagenes):
        ToolDecoracionAmbiente(pila_paneles, imagenes, Capa::TECHO) {}
