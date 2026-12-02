#ifndef TOOL_H
#define TOOL_H

#include <QStackedWidget>
#include <QWidget>

#include "editor/definiciones_de_mapa.h"

class Tool {
private:
    QStackedWidget* pila_paneles;
    QWidget* panel = nullptr;

protected:
    // La tool derivada arma su panel y lo registra aca. El stack pasa a ser su duenio.
    void registrar_panel(QWidget* panel_nuevo);

public:
    explicit Tool(QStackedWidget* pila_paneles);
    Tool(const Tool&) = delete;
    Tool& operator=(const Tool&) = delete;
    virtual ~Tool() = default;

    void mostrar_panel();

    // x e y son coordenadas del tile.
    // La accion principal es la del clic izquierdo
    virtual void accion_principal(int x, int y, Mapa& mapa) = 0;
    // La accion secundaria es la del clic derecho
    virtual void accion_secundaria(int x, int y, Mapa& mapa) = 0;
};

#endif
