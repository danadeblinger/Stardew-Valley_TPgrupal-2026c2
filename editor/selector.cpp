#include "selector.h"

#include "editor/tools/tool_suelo.h"
#include "editor/tools/tool_suelo_detalles.h"

Selector::Selector(
    QToolBar* barra_herramientas, QStackedWidget* pila_paneles,
    MapaVista& mapa_vista, CacheImagenes& imagenes):
    barra_herramientas(barra_herramientas),
    pila_paneles(pila_paneles),
    mapa_vista(mapa_vista),
    grupo_herramientas(new QActionGroup(barra_herramientas)),
    imagenes(imagenes)
{
    agregar_tool("Suelo", std::make_unique<ToolSuelo>(this->pila_paneles, this->imagenes));
    agregar_tool("Suelo Detalles", std::make_unique<ToolSueloDetalles>(this->pila_paneles));
}

void Selector::agregar_tool(const QString& nombre, std::unique_ptr<Tool> tool) {
    QAction* accion = this->barra_herramientas->addAction(nombre);
    this->grupo_herramientas->addAction(accion);
    accion->setCheckable(true);

    Tool* puntero = tool.get();
    QObject::connect(accion, &QAction::triggered, [this, puntero]() { seleccionar(puntero); });
    this->tools.push_back(std::move(tool));
}

void Selector::seleccionar(Tool* tool) {
    this->mapa_vista.setear_tool(tool);
    tool->mostrar_panel();
}