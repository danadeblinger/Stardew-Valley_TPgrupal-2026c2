#ifndef SELECTOR_H
#define SELECTOR_H

#include <memory>
#include <vector>

#include <QActionGroup>
#include <QStackedWidget>
#include <QString>
#include <QToolBar>

#include "mapa_vista.h"
#include "editor/tools/tool.h"

class Selector {
private:
    QToolBar* barra_herramientas;
    QStackedWidget* pila_paneles;
    MapaVista& mapa_vista;
    QActionGroup* grupo_herramientas;
    std::vector<std::unique_ptr<Tool>> tools;
    CacheImagenes& imagenes;

    void agregar_tool(const QString& nombre, std::unique_ptr<Tool> tool);
    void seleccionar(Tool* tool);

public:
    Selector(QToolBar* barra_herramientas, QStackedWidget* pila_paneles,
             MapaVista& mapa_vista, CacheImagenes& imagenes);
    Selector(const Selector&) = delete;
    Selector& operator=(const Selector&) = delete;
};

#endif
