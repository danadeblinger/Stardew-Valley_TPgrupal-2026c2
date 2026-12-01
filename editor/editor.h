#ifndef EDITOR_H
#define EDITOR_H

#include <QApplication>
#include <QMainWindow>
#include <QMenuBar>
#include <QToolBar>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QDockWidget>

#include "mapa_vista.h"

class Editor {
private:
    QApplication qtApp;
    QMainWindow ventana;

    QToolBar* barra_herramientas;
    QGraphicsScene* escena;
    QGraphicsView* vista;
    QDockWidget* panel_propiedades;

    std::unique_ptr<MapaVista> mapa_vista; 

    void configurar_menus();
    void configurar_barra_herramientas();
    void configurar_vista_central();
    void configurar_panel_derecho();

    void cargar_hoja_de_estilos();

public:
    Editor(int argc, char* argv[]);
    Editor(const Editor&) = delete;
    Editor& operator=(const Editor&) = delete;

    void ejecutar();
};

#endif
