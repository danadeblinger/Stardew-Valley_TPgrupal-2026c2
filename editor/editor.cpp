#include "editor.h"

#include <QLabel>
#include <QFile>
#include <QTextStream>

#include "common/common_constantes.h"

Editor::Editor(int argc, char* argv[]):
    qtApp(argc, argv)
{
    this->ventana.setWindowTitle("Editor de Niveles");
    this->ventana.resize(1024, 768);

    configurar_menus();
    configurar_barra_herramientas();
    configurar_vista_central();
    configurar_panel_derecho();

    cargar_hoja_de_estilos();

    this->ventana.show();
}

void Editor::ejecutar() {
    qtApp.exec();
}

void Editor::configurar_menus() {

    QMenu* menuArchivo = ventana.menuBar()->addMenu("Archivo");
    menuArchivo->addAction("Nuevo");
    menuArchivo->addAction("Abrir");
    menuArchivo->addAction("Guardar");

    QMenu* menuMapa = ventana.menuBar()->addMenu("Mapa");
    menuMapa->addAction("Cambiar Tamaño");

    QMenu* menuVista = ventana.menuBar()->addMenu("Vista");
    menuVista->addAction("Acercar");
    menuVista->addAction("Alejar");
}

void Editor::configurar_barra_herramientas() {
    barraHerramientas = new QToolBar("Herramientas", &(this->ventana));
    barraHerramientas->setMovable(false);
    ventana.addToolBar(Qt::LeftToolBarArea, barraHerramientas);

    QActionGroup* grupoHerramientas = new QActionGroup(barraHerramientas);

    QAction* accionSuelo = barraHerramientas->addAction("Suelo");
    grupoHerramientas->addAction(accionSuelo);
    accionSuelo->setCheckable(true);
    accionSuelo->setChecked(true);

    QAction* accionSueloDetalles = barraHerramientas->addAction("Suelo Detalles");
    grupoHerramientas->addAction(accionSueloDetalles);
    accionSueloDetalles->setCheckable(true);
}

void Editor::configurar_vista_central() {
    vistaMapa = new QGraphicsView(&ventana);
    
    // La escena pertenece directamente a la vista que la muestra
    escenaMapa = new QGraphicsScene(vistaMapa);
    escenaMapa->setSceneRect(0, 0, 800, 600);
    escenaMapa->setBackgroundBrush(QColor(45, 45, 45));

    vistaMapa->setScene(escenaMapa);
    ventana.setCentralWidget(vistaMapa);
}

void Editor::configurar_panel_derecho() {
    panelPropiedades = new QDockWidget("Propiedades", &ventana);

    panelPropiedades->setAllowedAreas(Qt::RightDockWidgetArea);
    panelPropiedades->setFeatures(QDockWidget::NoDockWidgetFeatures);

    QLabel* placeholder = new QLabel("Sin herramienta seleccionada", panelPropiedades);
    placeholder->setAlignment(Qt::AlignCenter);
    panelPropiedades->setWidget(placeholder);

    ventana.addDockWidget(Qt::RightDockWidgetArea, panelPropiedades);
}

void Editor::cargar_hoja_de_estilos() {
    QFile archivo(RUTA_ESTILO_EDITOR);
    if (archivo.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream flujo(&archivo);
        qtApp.setStyleSheet(flujo.readAll());
        archivo.close();
    }
}
