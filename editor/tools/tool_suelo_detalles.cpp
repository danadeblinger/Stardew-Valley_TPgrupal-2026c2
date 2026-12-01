#include "tool_suelo_detalles.h"

#include <QLabel>

ToolSueloDetalles::ToolSueloDetalles(QStackedWidget* pila_paneles):
    Tool(pila_paneles)
{
    QLabel* panel = new QLabel("Panel de Suelo");
    panel->setAlignment(Qt::AlignCenter);
    registrar_panel(panel);
}

void ToolSueloDetalles::accion_principal(int, int, Mapa&) {
    // TODO
}

void ToolSueloDetalles::accion_secundaria(int, int, Mapa&) {
    // TODO
}