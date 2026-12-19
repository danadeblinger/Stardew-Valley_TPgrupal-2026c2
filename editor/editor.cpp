#include "editor.h"

#include <QBrush>
#include <QColor>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFile>
#include <QFormLayout>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStatusBar>
#include <QTimer>
#include <QVBoxLayout>
#include <stdexcept>

#include "common/common_constantes.h"
#include "dialogo_mundos.h"
#include "validacion_mundo.h"

namespace {

QString texto_de(const std::string& texto) { return QString::fromUtf8(texto.c_str()); }

}  // namespace

Editor::Editor(int argc, char* argv[]): qtApp(argc, argv) {
    this->ventana.setWindowTitle("Editor de Mundos");
    this->ventana.resize(1200, 800);

    configurar_menus();
    configurar_barra_herramientas();
    configurar_vista_central();
    configurar_panel_derecho();
    configurar_panel_problemas();
    configurar_selector();
    cargar_hoja_de_estilos();

    this->mapa_vista->set_al_modificar([this]() {
        this->hay_cambios = true;
        actualizar_estado();
    });
    this->ventana.set_puede_cerrarse([this]() { return confirmar_descartar_cambios(); });
    actualizar_estado();
    this->ventana.show();
}

void Editor::ejecutar() {
    // Al arrancar se ofrece elegir un mundo para no empezar con la pantalla vacia
    QTimer::singleShot(0, &(this->ventana), [this]() { elegir_y_abrir_mundo(); });
    qtApp.exec();
}

void Editor::configurar_menus() {
    // ====== ARCHIVO ======
    QMenu* menu_archivo = this->ventana.menuBar()->addMenu("Archivo");
    QAction* accion_nuevo = menu_archivo->addAction(QString::fromUtf8("Nuevo mundo…"));
    QAction* accion_abrir = menu_archivo->addAction(QString::fromUtf8("Abrir mundo…"));
    this->accion_guardar = menu_archivo->addAction("Guardar mundo");
    menu_archivo->addSeparator();
    QAction* accion_salir = menu_archivo->addAction("Salir");
    accion_nuevo->setShortcut(QKeySequence::New);
    accion_abrir->setShortcut(QKeySequence::Open);
    this->accion_guardar->setShortcut(QKeySequence::Save);
    QObject::connect(accion_nuevo, &QAction::triggered, [this]() {
        if (confirmar_descartar_cambios()) {
            crear_mundo_nuevo();
        }
    });
    QObject::connect(accion_abrir, &QAction::triggered, [this]() { elegir_y_abrir_mundo(); });
    QObject::connect(this->accion_guardar, &QAction::triggered, [this]() { guardar_mundo(); });
    QObject::connect(accion_salir, &QAction::triggered, &(this->ventana), &QMainWindow::close);

    // ====== MUNDO ======
    QMenu* menu_mundo = this->ventana.menuBar()->addMenu("Mundo");
    this->accion_validar = menu_mundo->addAction("Validar mundo");
    this->accion_validar->setShortcut(QKeySequence(Qt::Key_F5));
    this->accion_tamanio =
            menu_mundo->addAction(QString::fromUtf8("Cambiar tamaño del mapa actual…"));
    QObject::connect(this->accion_validar, &QAction::triggered, [this]() { mostrar_validacion(); });
    QObject::connect(this->accion_tamanio, &QAction::triggered,
                     [this]() { cambiar_tamanio_mapa_actual(); });

    // ====== VISTA ======
    QMenu* menu_vista = this->ventana.menuBar()->addMenu("Vista");
    QAction* accion_acercar = menu_vista->addAction("Acercar");
    QAction* accion_alejar = menu_vista->addAction("Alejar");
    accion_acercar->setShortcut(QKeySequence::ZoomIn);
    accion_alejar->setShortcut(QKeySequence::ZoomOut);
    QObject::connect(accion_acercar, &QAction::triggered, [this]() { this->mapa_vista->acercar(); });
    QObject::connect(accion_alejar, &QAction::triggered, [this]() { this->mapa_vista->alejar(); });
}

void Editor::configurar_barra_herramientas() {
    this->barra_herramientas = new QToolBar("Herramientas", &(this->ventana));
    this->ventana.addToolBar(Qt::LeftToolBarArea, this->barra_herramientas);
    this->barra_herramientas->setMovable(false);
}

// Arriba una pestaña por mapa del mundo y debajo el mapa que se esta editando
void Editor::configurar_vista_central() {
    QWidget* central = new QWidget(&(this->ventana));
    QVBoxLayout* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    this->pestanias = new QTabBar(central);
    this->pestanias->setExpanding(false);
    this->pestanias->setDrawBase(false);
    for (int i = 0; i < CANTIDAD_MAPAS_MUNDO; ++i) {
        this->pestanias->addTab(QString::fromUtf8(TITULOS_MAPAS_MUNDO[i]));
    }
    layout->addWidget(this->pestanias);
    QObject::connect(this->pestanias, &QTabBar::currentChanged, central,
                     [this](int indice) { mostrar_mapa(indice); });

    this->vista = new QGraphicsView(central);
    layout->addWidget(this->vista, 1);
    this->ventana.setCentralWidget(central);

    this->escena = new QGraphicsScene(this->vista);
    this->vista->setScene(this->escena);
    this->escena->setBackgroundBrush(QColor(45, 45, 45));
    this->mapa_vista =
            std::make_unique<MapaVista>(this->escena, this->vista, this->cache_imagenes);
}

void Editor::configurar_panel_derecho() {
    this->panel_herramienta = new QDockWidget("Herramienta", &(this->ventana));
    this->panel_herramienta->setAllowedAreas(Qt::RightDockWidgetArea);
    this->panel_herramienta->setFeatures(QDockWidget::NoDockWidgetFeatures);

    this->pila_paneles = new QStackedWidget(this->panel_herramienta);
    QLabel* placeholder = new QLabel("Sin herramienta seleccionada", this->pila_paneles);
    this->pila_paneles->addWidget(placeholder);
    placeholder->setAlignment(Qt::AlignCenter);

    this->panel_herramienta->setWidget(this->pila_paneles);
    this->ventana.addDockWidget(Qt::RightDockWidgetArea, this->panel_herramienta);
}

void Editor::configurar_panel_problemas() {
    this->panel_problemas =
            new QDockWidget(QString::fromUtf8("Validación del mundo"), &(this->ventana));
    this->panel_problemas->setAllowedAreas(Qt::BottomDockWidgetArea);
    this->panel_problemas->setFeatures(QDockWidget::NoDockWidgetFeatures);
    this->lista_problemas = new QListWidget(this->panel_problemas);
    this->lista_problemas->setWordWrap(true);
    this->lista_problemas->setMaximumHeight(150);
    this->panel_problemas->setWidget(this->lista_problemas);
    this->ventana.addDockWidget(Qt::BottomDockWidgetArea, this->panel_problemas);
    this->panel_problemas->hide();
}

void Editor::configurar_selector() {
    this->selector = std::make_unique<Selector>(this->barra_herramientas, this->pila_paneles,
                                                *this->mapa_vista, this->cache_imagenes);
}

void Editor::cargar_hoja_de_estilos() {
    const QString ruta = RUTA_ESTILO_EDITOR;
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        throw std::runtime_error("No se pudo abrir el estilo: " + ruta.toStdString());
    const QString extra =
            "QDialog, QMessageBox { background-color: #252526; }"
            "QLabel, QRadioButton, QCheckBox { color: #e0e0e0; }"
            "QPushButton { background-color: #3e3e42; color: #e0e0e0; border: 1px solid #555555;"
            " border-radius: 4px; padding: 6px 14px; }"
            "QPushButton:hover { background-color: #4a4a50; }"
            "QPushButton:disabled { color: #777777; }"
            "QLineEdit, QComboBox, QSpinBox { background-color: #1e1e1e; color: #e0e0e0;"
            " border: 1px solid #3c3c3c; padding: 4px; }"
            "QListWidget { color: #e0e0e0; }"
            "QTabBar::tab { background-color: #2d2d2d; color: #cccccc; padding: 8px 18px;"
            " border: 1px solid #3c3c3c; }"
            "QTabBar::tab:selected { background-color: #007acc; color: white; }"
            "QTabBar::tab:disabled { color: #777777; }"
            "QStatusBar { color: #cccccc; }"
            "QComboBox QAbstractItemView { background-color: #1e1e1e; color: #e0e0e0;"
            " selection-background-color: #007acc; selection-color: white; }";
    this->ventana.setStyleSheet(QString::fromUtf8(archivo.readAll()) + extra);
}

void Editor::mostrar_mapa(int indice) {
    if (!this->hay_mundo || indice < 0 || indice >= CANTIDAD_MAPAS_MUNDO) {
        return;
    }
    this->mapa_vista->setear_nuevo_mapa(this->mundo_actual.mapas[indice]);
    actualizar_estado();
}

void Editor::poner_mundo(Mundo&& mundo, bool con_cambios) {
    this->mundo_actual = std::move(mundo);
    this->hay_mundo = true;
    this->hay_cambios = con_cambios;
    {
        const QSignalBlocker bloqueo(this->pestanias);
        this->pestanias->setCurrentIndex(0);
    }
    mostrar_mapa(0);
}

void Editor::actualizar_estado() {
    QString titulo = "Editor de Mundos";
    if (this->hay_mundo) {
        titulo += QString::fromUtf8(" — ") + texto_de(this->mundo_actual.nombre) +
                  QString::fromUtf8(this->hay_cambios ? " *" : "");
    }
    this->ventana.setWindowTitle(titulo);

    this->pestanias->setEnabled(this->hay_mundo);
    this->accion_guardar->setEnabled(this->hay_mundo);
    this->accion_validar->setEnabled(this->hay_mundo);
    this->accion_tamanio->setEnabled(this->hay_mundo);

    if (this->hay_mundo) {
        const Mapa& mapa = this->mundo_actual.mapas[this->pestanias->currentIndex()];
        this->ventana.statusBar()->showMessage(
                QString::fromUtf8("Mapa '%1': %2 x %3 tiles%4")
                        .arg(texto_de(mapa.nombre))
                        .arg(mapa.ancho)
                        .arg(mapa.alto)
                        .arg(QString::fromUtf8(this->hay_cambios ?
                                                       "  |  hay cambios sin guardar" :
                                                       "")));
    } else {
        this->ventana.statusBar()->showMessage(
                QString::fromUtf8("Archivo > Nuevo mundo… o Abrir mundo… para empezar"));
    }
}

std::vector<std::string> Editor::mostrar_validacion() {
    std::vector<std::string> problemas;
    if (!this->hay_mundo) {
        return problemas;
    }
    problemas = validar_mundo(this->mundo_actual);
    this->lista_problemas->clear();
    if (problemas.empty()) {
        QListWidgetItem* item = new QListWidgetItem(QString::fromUtf8(
                "✔ El mundo es válido: el juego lo va a ofrecer al crear una partida."));
        item->setForeground(QBrush(QColor(110, 200, 120)));
        this->lista_problemas->addItem(item);
    }
    for (const std::string& problema: problemas) {
        QListWidgetItem* item = new QListWidgetItem(QString::fromUtf8("✖ ") + texto_de(problema));
        item->setForeground(QBrush(QColor(240, 120, 110)));
        this->lista_problemas->addItem(item);
    }
    this->panel_problemas->show();
    return problemas;
}

bool Editor::confirmar_descartar_cambios() {
    if (!this->hay_mundo || !this->hay_cambios) {
        return true;
    }
    QMessageBox caja(&(this->ventana));
    caja.setWindowTitle("Cambios sin guardar");
    caja.setText(QString::fromUtf8("El mundo '%1' tiene cambios sin guardar.")
                         .arg(texto_de(this->mundo_actual.nombre)));
    QPushButton* guardar = caja.addButton("Guardar", QMessageBox::AcceptRole);
    QPushButton* descartar = caja.addButton("Descartar", QMessageBox::DestructiveRole);
    caja.addButton("Cancelar", QMessageBox::RejectRole);
    caja.exec();
    if (caja.clickedButton() == guardar) {
        return guardar_mundo();
    }
    return caja.clickedButton() == descartar;
}

void Editor::elegir_y_abrir_mundo() {
    if (!confirmar_descartar_cambios()) {
        return;
    }
    const EleccionMundo eleccion = elegir_mundo(&(this->ventana), this->gestor_mundos);
    if (eleccion.accion == EleccionMundo::Accion::ABRIR) {
        abrir_mundo(eleccion.nombre);
    } else if (eleccion.accion == EleccionMundo::Accion::NUEVO) {
        crear_mundo_nuevo();
    }
}

void Editor::abrir_mundo(const std::string& nombre) {
    try {
        poner_mundo(this->gestor_mundos.cargar(nombre), false);
    } catch (const std::exception& error) {
        QMessageBox::warning(&(this->ventana), "No se pudo abrir el mundo",
                             texto_de(error.what()));
        return;
    }
    mostrar_validacion();
}

void Editor::crear_mundo_nuevo() {
    const std::optional<DatosNuevoMundo> datos =
            pedir_nuevo_mundo(&(this->ventana), this->gestor_mundos);
    if (!datos.has_value()) {
        return;
    }
    try {
        Mundo mundo = datos->copiar_de.empty() ? GestorMundos::crear_en_blanco(datos->nombre) :
                                                 this->gestor_mundos.cargar(datos->copiar_de);
        mundo.nombre = datos->nombre;
        poner_mundo(std::move(mundo), true);
    } catch (const std::exception& error) {
        QMessageBox::warning(&(this->ventana), "No se pudo crear el mundo",
                             texto_de(error.what()));
        return;
    }
    mostrar_validacion();
}

// Devuelve true solo si el mundo quedo guardado
bool Editor::guardar_mundo() {
    if (!this->hay_mundo) {
        return false;
    }
    const std::vector<std::string> problemas = mostrar_validacion();
    if (!problemas.empty()) {
        const auto respuesta = QMessageBox::question(
                &(this->ventana), QString::fromUtf8("El mundo no es válido"),
                QString::fromUtf8("El mundo tiene %1 problema(s) (están en el panel de abajo).\n"
                                  "Si lo guardás así, el juego no lo va a ofrecer al crear una "
                                  "partida hasta que los arregles.\n\n¿Guardarlo igual como "
                                  "borrador?")
                        .arg(problemas.size()),
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if (respuesta != QMessageBox::Yes) {
            return false;
        }
    }
    try {
        this->gestor_mundos.guardar(this->mundo_actual);
    } catch (const std::exception& error) {
        QMessageBox::warning(&(this->ventana), "No se pudo guardar", texto_de(error.what()));
        return false;
    }
    this->hay_cambios = false;
    actualizar_estado();
    if (problemas.empty()) {
        QMessageBox::information(
                &(this->ventana), "Mundo guardado",
                QString::fromUtf8("Mundo '%1' guardado.\nAparece en \"Crear partida\" la próxima "
                                  "vez que arranque el servidor.")
                        .arg(texto_de(this->mundo_actual.nombre)));
    }
    return true;
}

void Editor::cambiar_tamanio_mapa_actual() {
    if (!this->hay_mundo) {
        return;
    }
    const Mapa& mapa = this->mundo_actual.mapas[this->pestanias->currentIndex()];
    QDialog dialogo(&(this->ventana));
    dialogo.setWindowTitle(QString::fromUtf8("Cambiar tamaño del mapa"));
    QFormLayout layout(&dialogo);
    QSpinBox spin_ancho(&dialogo);
    spin_ancho.setRange(TAMANIO_MINIMO_MAPA, TAMANIO_MAXIMO_MAPA);
    spin_ancho.setValue(mapa.ancho);
    QSpinBox spin_alto(&dialogo);
    spin_alto.setRange(TAMANIO_MINIMO_MAPA, TAMANIO_MAXIMO_MAPA);
    spin_alto.setValue(mapa.alto);
    layout.addRow("Ancho (tiles):", &spin_ancho);
    layout.addRow("Alto (tiles):", &spin_alto);
    QDialogButtonBox botones(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialogo);
    layout.addRow(&botones);
    QObject::connect(&botones, &QDialogButtonBox::accepted, &dialogo, &QDialog::accept);
    QObject::connect(&botones, &QDialogButtonBox::rejected, &dialogo, &QDialog::reject);
    if (dialogo.exec() == QDialog::Accepted) {
        cambiar_tamanio_mapa(spin_ancho.value(), spin_alto.value());
    }
}

void Editor::cambiar_tamanio_mapa(int nuevo_ancho, int nuevo_alto) {
    if (!this->hay_mundo || nuevo_ancho <= 0 || nuevo_alto <= 0) {
        return;
    }
    Mapa& mapa = this->mundo_actual.mapas[this->pestanias->currentIndex()];
    for (auto& capa: mapa.tiles) {
        capa.resize(nuevo_alto, std::vector<int>(nuevo_ancho, ID_SIN_TILE));
        for (int fila = 0; fila < nuevo_alto; ++fila) {
            capa[fila].resize(nuevo_ancho, ID_SIN_TILE);
        }
    }
    mapa.ancho = nuevo_ancho;
    mapa.alto = nuevo_alto;
    quitar_elementos_fuera_del_mapa(mapa);
    this->mapa_vista->notificar_cambio_tamanio_mapa();
    this->hay_cambios = true;
    actualizar_estado();
}

void Editor::quitar_elementos_fuera_del_mapa(Mapa& mapa) {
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
