#ifndef EDITOR_H
#define EDITOR_H

#include <memory>
#include <optional>

#include <QApplication>
#include <QMainWindow>
#include <QMenuBar>
#include <QToolBar>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QDockWidget>
#include <QStackedWidget>

#include "definiciones_de_mapa.h"
#include "mapa_vista.h"
#include "gestor_archivo_mapa.h"
#include "selector.h"
#include "cache_imagenes.h"

class Editor {
private:
    QApplication qtApp;
    QMainWindow ventana;

    QToolBar* barra_herramientas;
    QGraphicsScene* escena;
    QGraphicsView* vista;
    QDockWidget* panel_herramienta;
    QStackedWidget* pila_paneles;

    GestorArchivoMapa gestor_archivo_mapa;
    CacheImagenes cache_imagenes;

    std::optional<Mapa> mapa_actual;
    std::unique_ptr<MapaVista> mapa_vista;
    std::unique_ptr<Selector> selector;

    void configurar_selector(); 

    void configurar_menus();
    void configurar_barra_herramientas();
    void configurar_vista_central();
    void configurar_panel_derecho();

    void cargar_hoja_de_estilos();

    void cambiar_tamanio_mapa(int nuevo_ancho, int nuevo_alto);
    void quitar_elementos_fuera_del_mapa();

public:
    Editor(int argc, char* argv[]);
    Editor(const Editor&) = delete;
    Editor& operator=(const Editor&) = delete;

    void ejecutar();
};

#endif
