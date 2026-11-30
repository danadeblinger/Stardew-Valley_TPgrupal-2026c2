#ifndef EDITOR_H
#define EDITOR_H

#include <QApplication>
#include <QMainWindow>
#include <QMenuBar>
#include <QToolBar>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QDockWidget>

class Editor {
private:
    QApplication qtApp;
    QMainWindow ventana;

    QToolBar* barra_herramientas;
    QGraphicsScene* escena_mapa;
    QGraphicsView* vista_mapa;
    QDockWidget* panel_propiedades;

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
