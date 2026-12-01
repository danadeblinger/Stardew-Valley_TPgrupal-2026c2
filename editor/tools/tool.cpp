#include "tool.h"

Tool::Tool(QStackedWidget* pila_paneles):
    pila_paneles(pila_paneles)
{}

void Tool::registrar_panel(QWidget* panel_nuevo) {
    this->panel = panel_nuevo;
    this->pila_paneles->addWidget(this->panel);
}

void Tool::mostrar_panel() {
    this->pila_paneles->setCurrentWidget(this->panel);
}
