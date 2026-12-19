#ifndef EDITOR_H
#define EDITOR_H

#include <QApplication>
#include <QCloseEvent>
#include <QDockWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QMenuBar>
#include <QStackedWidget>
#include <QTabBar>
#include <QToolBar>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "cache_imagenes.h"
#include "definiciones_de_mapa.h"
#include "gestor_mundos.h"
#include "mapa_vista.h"
#include "mundo.h"
#include "selector.h"

// Ventana principal: antes de cerrarse le pregunta al editor si hay cambios sin guardar
class VentanaEditor: public QMainWindow {
private:
    std::function<bool()> puede_cerrarse;

protected:
    void closeEvent(QCloseEvent* evento) override {
        if (!puede_cerrarse || puede_cerrarse()) {
            evento->accept();
        } else {
            evento->ignore();
        }
    }

public:
    void set_puede_cerrarse(std::function<bool()> funcion) {
        puede_cerrarse = std::move(funcion);
    }
};

class Editor {
private:
    QApplication qtApp;
    VentanaEditor ventana;
    QToolBar* barra_herramientas;
    QGraphicsScene* escena;
    QGraphicsView* vista;
    QTabBar* pestanias;
    QDockWidget* panel_herramienta;
    QDockWidget* panel_problemas;
    QListWidget* lista_problemas;
    QStackedWidget* pila_paneles;
    QAction* accion_guardar;
    QAction* accion_validar;
    QAction* accion_tamanio;
    GestorMundos gestor_mundos;
    CacheImagenes cache_imagenes;
    // Los mapas del mundo no cambian de direccion: la vista guarda punteros a ellos
    Mundo mundo_actual;
    bool hay_mundo = false;
    bool hay_cambios = false;
    std::unique_ptr<MapaVista> mapa_vista;
    std::unique_ptr<Selector> selector;

    void configurar_selector();
    void configurar_menus();
    void configurar_barra_herramientas();
    void configurar_vista_central();
    void configurar_panel_derecho();
    void configurar_panel_problemas();
    void cargar_hoja_de_estilos();

    void mostrar_mapa(int indice);
    void poner_mundo(Mundo&& mundo, bool con_cambios);
    void actualizar_estado();
    // Valida el mundo, muestra los problemas en el panel de abajo y los devuelve
    std::vector<std::string> mostrar_validacion();

    bool confirmar_descartar_cambios();
    void elegir_y_abrir_mundo();
    void abrir_mundo(const std::string& nombre);
    void crear_mundo_nuevo();
    bool guardar_mundo();
    void cambiar_tamanio_mapa_actual();
    void cambiar_tamanio_mapa(int nuevo_ancho, int nuevo_alto);
    void quitar_elementos_fuera_del_mapa(Mapa& mapa);

public:
    Editor(int argc, char* argv[]);
    Editor(const Editor&) = delete;
    Editor& operator=(const Editor&) = delete;

    void ejecutar();
};

#endif
