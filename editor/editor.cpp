#include "editor.h"

#include <vector>

#include <QLabel>
#include <QFile>
#include <QTextStream>
#include <QDialog>
#include <QFormLayout>
#include <QSpinBox>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QMessageBox>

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

    // ====== ARCHIVO ======

    QMenu* menu_archivo = this->ventana.menuBar()->addMenu("Archivo");
    menu_archivo->addAction("Nuevo");
    QAction* accion_abrir = menu_archivo->addAction("Abrir");
    QAction* accion_guardar = menu_archivo->addAction("Guardar");

    QObject::connect(accion_abrir, &QAction::triggered, [this]() {
        const QString ruta = QFileDialog::getOpenFileName(
            &this->ventana,
            "Abrir mapa",
            RUTA_DIRECTORIO_MAPAS,
            "Mapas TOML (*.toml);;Todos los archivos (*)"
        );

        if (ruta.isEmpty()) {
            return;
        }

        std::optional<Mapa> mapa = this->gestor_archivo_mapa.cargar(ruta.toStdString());
        if (!mapa.has_value()) {
            QMessageBox::warning(&this->ventana, "No se pudo abrir",
                                "El archivo no es un mapa válido:\n" + ruta);
            return;
        }
        this->mapa_actual = std::move(mapa.value());
        this->mapa_vista->setear_nuevo_mapa(this->mapa_actual.value());
    });

    QObject::connect(accion_guardar, &QAction::triggered, [this]() {
        if (!this->mapa_actual.has_value()) {
            return;
        }
        const QString carpeta = QFileDialog::getExistingDirectory(
                &this->ventana,
                "Guardar mapa en la carpeta",
                RUTA_DIRECTORIO_MAPAS);
        if (carpeta.isEmpty()) {
            return;
        }
        try {
            this->gestor_archivo_mapa.guardar(this->mapa_actual.value(), carpeta.toStdString());
        } catch (const std::exception& error) {
            QMessageBox::warning(&this->ventana, "No se pudo guardar",
                                QString::fromUtf8(error.what()));
        }
    });

    // ====== MAPA ======

    QMenu* menu_mapa = this->ventana.menuBar()->addMenu("Mapa");
    QAction* accion_cambiar_tamanio = menu_mapa->addAction("Cambiar Tamaño");

    QObject::connect(accion_cambiar_tamanio, &QAction::triggered, [this]() {
        if (!this->mapa_actual.has_value()) {
            return;
        }

        QDialog dialogo(&this->ventana);
        dialogo.setWindowTitle("Cambiar Tamaño del Mapa");

        QFormLayout layout(&dialogo);

        QSpinBox spin_ancho(&dialogo);
        spin_ancho.setRange(TAMANIO_MINIMO_MAPA, TAMANIO_MAXIMO_MAPA);
        spin_ancho.setValue(this->mapa_actual->ancho);

        QSpinBox spin_alto(&dialogo);
        spin_alto.setRange(TAMANIO_MINIMO_MAPA, TAMANIO_MAXIMO_MAPA);
        spin_alto.setValue(this->mapa_actual->alto);

        layout.addRow("Ancho (tiles):", &spin_ancho);
        layout.addRow("Alto (tiles):", &spin_alto);

        QDialogButtonBox botones(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialogo);
        layout.addRow(&botones);

        QObject::connect(&botones, &QDialogButtonBox::accepted, &dialogo, &QDialog::accept);
        QObject::connect(&botones, &QDialogButtonBox::rejected, &dialogo, &QDialog::reject);

        if (dialogo.exec() == QDialog::Accepted) {
            cambiar_tamanio_mapa(spin_ancho.value(), spin_alto.value());
        }
    });

    // ====== VISTA ======

    QMenu* menu_vista = this->ventana.menuBar()->addMenu("Vista");
    QAction* accion_acercar = menu_vista->addAction("Acercar");
    QAction* accion_alejar = menu_vista->addAction("Alejar");
    accion_acercar->setShortcut(QKeySequence::ZoomIn);
    accion_alejar->setShortcut(QKeySequence::ZoomOut);
    QObject::connect(accion_acercar, &QAction::triggered, [this]() {
        this->mapa_vista->acercar();
    });
    QObject::connect(accion_alejar, &QAction::triggered, [this]() {
        this->mapa_vista->alejar();
    });
}

void Editor::cambiar_tamanio_mapa(int nuevo_ancho, int nuevo_alto) {
     if (!this->mapa_actual.has_value() || nuevo_ancho <= 0 || nuevo_alto <= 0) {
        return;
    }

    Mapa& mapa = this->mapa_actual.value();

    for (auto& capa : mapa.tiles) {
        capa.resize(nuevo_alto, std::vector<int>(nuevo_ancho, ID_SIN_TILE));
        for (int fila = 0; fila < nuevo_alto; ++fila) {
            capa[fila].resize(nuevo_ancho, ID_SIN_TILE);
        }
    }

    mapa.ancho = nuevo_ancho;
    mapa.alto = nuevo_alto;
    quitar_elementos_fuera_del_mapa();

    this->mapa_vista->notificar_cambio_tamanio_mapa();
}

void Editor::quitar_elementos_fuera_del_mapa() {
    Mapa& mapa = this->mapa_actual.value();
    const auto fuera = [&mapa](const auto& elemento) {
        return elemento.x >= mapa.ancho || elemento.y >= mapa.alto;
    };
    std::erase_if(mapa.apariciones, fuera);
    std::erase_if(mapa.portales, fuera);
    std::erase_if(mapa.trampas, fuera);
    std::erase_if(mapa.cofres_oro, fuera);
    std::erase_if(mapa.minerales, fuera);
    std::erase_if(mapa.npcs, fuera);
    std::erase_if(mapa.camas, fuera);
    std::erase_if(mapa.sets_comunitarios, fuera);
    std::erase_if(mapa.enemigos, [&](const Enemigo& e) {
        return fuera(e) || (e.pareja.has_value() && (e.pareja->first >= mapa.ancho ||
                                                     e.pareja->second >= mapa.alto));
    });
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
