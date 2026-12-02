#include "selector.h"

#include <utility>

#include "editor/tools/tool_decoracion_ambiente.h"
#include "editor/tools/tool_elementos.h"
#include "editor/tools/tool_suelo.h"
#include "editor/tools/tool_suelo_detalles.h"
#include "editor/tools/tool_techo.h"

Selector::Selector(QToolBar* barra_herramientas, QStackedWidget* pila_paneles,
                   MapaVista& mapa_vista, CacheImagenes& imagenes):
        barra_herramientas(barra_herramientas),
        pila_paneles(pila_paneles),
        mapa_vista(mapa_vista),
        grupo_herramientas(new QActionGroup(barra_herramientas)),
        imagenes(imagenes) {
    agregar_tool("Suelo", std::make_unique<ToolSuelo>(this->pila_paneles, this->imagenes));
    agregar_tool("Suelo Detalles",
                 std::make_unique<ToolSueloDetalles>(this->pila_paneles, this->imagenes));
    agregar_tool("Decoración ambiente",
                 std::make_unique<ToolDecoracionAmbiente>(this->pila_paneles, this->imagenes));
    agregar_tool("Techo", std::make_unique<ToolTecho>(this->pila_paneles, this->imagenes));
    agregar_tool("Aparición", std::make_unique<ToolAparicion>(this->pila_paneles));
    agregar_tool("Portal", std::make_unique<ToolPortal>(this->pila_paneles));
    agregar_tool("Enemigo", std::make_unique<ToolEnemigo>(this->pila_paneles));
    agregar_tool("Trampa", std::make_unique<ToolTrampa>(this->pila_paneles));
    agregar_tool("Cofre de oro", std::make_unique<ToolCofreOro>(this->pila_paneles));
    agregar_tool("Mineral", std::make_unique<ToolMineral>(this->pila_paneles));
    agregar_tool("NPC", std::make_unique<ToolNPC>(this->pila_paneles));
    agregar_tool("Cama", std::make_unique<ToolCama>(this->pila_paneles));
    agregar_tool("Set comunitario", std::make_unique<ToolSetComunitario>(this->pila_paneles));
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
