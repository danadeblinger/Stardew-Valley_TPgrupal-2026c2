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

    QMenu* menu_archivo = this->ventana.menuBar()->addMenu("Archivo");
    menu_archivo->addAction("Nuevo");
    menu_archivo->addAction("Abrir");
    menu_archivo->addAction("Guardar");

    QMenu* menu_mapa = this->ventana.menuBar()->addMenu("Mapa");
    menu_mapa->addAction("Cambiar Tamaño");

    QMenu* menu_vista = this->ventana.menuBar()->addMenu("Vista");
    menu_vista->addAction("Acercar");
    menu_vista->addAction("Alejar");
}

void Editor::configurar_barra_herramientas() {
    this->barra_herramientas = new QToolBar("Herramientas", &(this->ventana));
    this->barra_herramientas->setMovable(false);
    this->ventana.addToolBar(Qt::LeftToolBarArea, this->barra_herramientas);

    QActionGroup* grupo_herramientas = new QActionGroup(this->barra_herramientas);

    QAction* accion_suelo = this->barra_herramientas->addAction("Suelo");
    grupo_herramientas->addAction(accion_suelo);
    accion_suelo->setCheckable(true);
    accion_suelo->setChecked(true);

    QAction* accion_suelo_detalles = this->barra_herramientas->addAction("Suelo Detalles");
    grupo_herramientas->addAction(accion_suelo_detalles);
    accion_suelo_detalles->setCheckable(true);
}

void Editor::configurar_vista_central() {
    this->vista = new QGraphicsView(&ventana);
    ventana.setCentralWidget(this->vista);

    this->escena = new QGraphicsScene(this->vista);
    this->vista->setScene(this->escena);
    this->escena->setBackgroundBrush(QColor(45, 45, 45));

    this->mapa_vista = std::make_unique<MapaVista>(this->escena, this->vista);
}

void Editor::configurar_panel_derecho() {
    this->panel_propiedades = new QDockWidget("Propiedades", &(this->ventana));

    this->panel_propiedades->setAllowedAreas(Qt::RightDockWidgetArea);
    this->panel_propiedades->setFeatures(QDockWidget::NoDockWidgetFeatures);

    QLabel* placeholder = new QLabel("Sin herramienta seleccionada", this->panel_propiedades);
    this->panel_propiedades->setWidget(placeholder);
    placeholder->setAlignment(Qt::AlignCenter);

    this->ventana.addDockWidget(Qt::RightDockWidgetArea, this->panel_propiedades);
}

void Editor::cargar_hoja_de_estilos() {
    const QString ruta = RUTA_ESTILO_EDITOR;
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        throw std::runtime_error(
            "No se pudo abrir el estilo: " + ruta.toStdString());
    this->ventana.setStyleSheet(QString::fromUtf8(archivo.readAll()));
}
