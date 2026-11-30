#ifndef SELECTOR_H
#define SELECTOR_H

#include <QToolBar>
#include <QDockWidget>

class Selector {
private:
    QToolBar* barraHerramientas;
    QDockWidget* panelPropiedades;

public:
    Selector();
    Selector(const Selector&) = delete;
    Selector& operator=(const Selector&) = delete;
};

#endif
