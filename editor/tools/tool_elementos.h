#ifndef TOOL_ELEMENTOS_H
#define TOOL_ELEMENTOS_H

#include <QCheckBox>
#include <QComboBox>
#include <QLineEdit>
#include <QSpinBox>

#include "tool.h"

// Tools que colocan elementos de juego sobre el mapa.
// Clic izquierdo: pone el elemento (si ya hay uno del mismo tipo en ese tile lo reemplaza).
// Clic derecho: saca el elemento que hay en ese tile.
// Cada una tiene su panel con lo necesario para configurarla.

class ToolAparicion: public Tool {
public:
    explicit ToolAparicion(QStackedWidget* pila_paneles);
    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

class ToolPortal: public Tool {
private:
    QLineEdit* destino;
    QSpinBox* destino_x;
    QSpinBox* destino_y;
    QSpinBox* ancho;
    QSpinBox* alto;
    QCheckBox* escalera;

public:
    explicit ToolPortal(QStackedWidget* pila_paneles);
    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

class ToolEnemigo: public Tool {
private:
    QComboBox* tipo;
    QComboBox* llama;
    QSpinBox* pareja_dx;
    QSpinBox* pareja_dy;

public:
    explicit ToolEnemigo(QStackedWidget* pila_paneles);
    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

class ToolTrampa: public Tool {
private:
    QComboBox* tipo;

public:
    explicit ToolTrampa(QStackedWidget* pila_paneles);
    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

class ToolCofreOro: public Tool {
public:
    explicit ToolCofreOro(QStackedWidget* pila_paneles);
    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

class ToolMineral: public Tool {
private:
    QComboBox* tipo;

public:
    explicit ToolMineral(QStackedWidget* pila_paneles);
    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

class ToolNPC: public Tool {
private:
    QComboBox* tipo;

public:
    explicit ToolNPC(QStackedWidget* pila_paneles);
    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

class ToolCama: public Tool {
private:
    QSpinBox* ancho;
    QSpinBox* alto;

public:
    explicit ToolCama(QStackedWidget* pila_paneles);
    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

class ToolSetComunitario: public Tool {
private:
    QComboBox* set;
    QSpinBox* ancho;
    QSpinBox* alto;

public:
    explicit ToolSetComunitario(QStackedWidget* pila_paneles);
    void accion_principal(int x, int y, Mapa& mapa) override;
    void accion_secundaria(int x, int y, Mapa& mapa) override;
};

#endif
