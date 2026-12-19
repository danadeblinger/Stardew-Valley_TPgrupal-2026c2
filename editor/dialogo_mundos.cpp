#include "dialogo_mundos.h"

#include <QComboBox>
#include <QDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QVBoxLayout>
#include <exception>
#include <vector>

#include "validacion_mundo.h"

namespace {

QString texto_de(const std::string& texto) { return QString::fromUtf8(texto.c_str()); }

// Dice si el mundo se puede jugar. Abrirlo para validarlo es barato (son 5 archivos)
QString estado_del_mundo(const GestorMundos& gestor, const std::string& nombre) {
    try {
        const std::vector<std::string> problemas = validar_mundo(gestor.cargar(nombre));
        if (problemas.empty()) {
            return QString::fromUtf8("✔ Mundo válido: el juego lo ofrece al crear una partida.");
        }
        return QString::fromUtf8("✖ Tiene %1 problema(s): el juego no lo ofrece hasta que se "
                                 "arreglen. Abrilo para ver cuáles son.")
                .arg(problemas.size());
    } catch (const std::exception& error) {
        return QString::fromUtf8("✖ No se puede abrir: ") + texto_de(error.what());
    }
}

}  // namespace

EleccionMundo elegir_mundo(QWidget* padre, const GestorMundos& gestor) {
    QDialog dialogo(padre);
    dialogo.setWindowTitle("Mundos");
    dialogo.resize(460, 380);
    QVBoxLayout* layout = new QVBoxLayout(&dialogo);

    layout->addWidget(new QLabel(QString::fromUtf8("Elegí un mundo para editar, o creá uno nuevo:")));
    QListWidget* lista = new QListWidget(&dialogo);
    layout->addWidget(lista, 1);
    QLabel* estado = new QLabel(&dialogo);
    estado->setWordWrap(true);
    estado->setMinimumHeight(48);
    layout->addWidget(estado);

    QHBoxLayout* botones = new QHBoxLayout;
    layout->addLayout(botones);
    QPushButton* boton_abrir = new QPushButton("Abrir", &dialogo);
    QPushButton* boton_nuevo = new QPushButton(QString::fromUtf8("Nuevo mundo…"), &dialogo);
    QPushButton* boton_eliminar = new QPushButton("Eliminar", &dialogo);
    QPushButton* boton_cancelar = new QPushButton("Cancelar", &dialogo);
    botones->addWidget(boton_abrir);
    botones->addWidget(boton_nuevo);
    botones->addWidget(boton_eliminar);
    botones->addStretch();
    botones->addWidget(boton_cancelar);

    EleccionMundo eleccion;

    const auto recargar = [&]() {
        lista->clear();
        for (const std::string& nombre: gestor.listar()) {
            lista->addItem(texto_de(nombre));
        }
        if (lista->count() > 0) {
            lista->setCurrentRow(0);
        }
        const bool hay = lista->count() > 0;
        boton_abrir->setEnabled(hay);
        boton_eliminar->setEnabled(hay);
        if (!hay) {
            estado->setText(QString::fromUtf8(
                    "Todavía no hay mundos. Creá uno con \"Nuevo mundo…\"."));
        }
    };
    const auto elegido = [&]() -> std::string {
        const QListWidgetItem* item = lista->currentItem();
        return item == nullptr ? std::string() : item->text().toStdString();
    };

    QObject::connect(lista, &QListWidget::currentRowChanged, &dialogo, [&](int fila) {
        if (fila >= 0) {
            estado->setText(estado_del_mundo(gestor, elegido()));
        }
    });
    const auto abrir = [&]() {
        eleccion.accion = EleccionMundo::Accion::ABRIR;
        eleccion.nombre = elegido();
        dialogo.accept();
    };
    QObject::connect(boton_abrir, &QPushButton::clicked, &dialogo, abrir);
    QObject::connect(lista, &QListWidget::itemDoubleClicked, &dialogo, abrir);
    QObject::connect(boton_nuevo, &QPushButton::clicked, &dialogo, [&]() {
        eleccion.accion = EleccionMundo::Accion::NUEVO;
        dialogo.accept();
    });
    QObject::connect(boton_eliminar, &QPushButton::clicked, &dialogo, [&]() {
        const std::string nombre = elegido();
        if (nombre.empty()) {
            return;
        }
        if (gestor.listar().size() <= 1) {
            QMessageBox::warning(&dialogo, "No se puede eliminar",
                                 QString::fromUtf8("Es el único mundo. El servidor necesita al "
                                                   "menos uno para poder arrancar."));
            return;
        }
        const auto respuesta = QMessageBox::question(
                &dialogo, "Eliminar mundo",
                QString::fromUtf8("¿Eliminar el mundo '%1' y sus 5 mapas?\nNo se puede deshacer.")
                        .arg(texto_de(nombre)),
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if (respuesta != QMessageBox::Yes) {
            return;
        }
        try {
            gestor.eliminar(nombre);
        } catch (const std::exception& error) {
            QMessageBox::warning(&dialogo, "No se pudo eliminar", texto_de(error.what()));
        }
        recargar();
    });
    QObject::connect(boton_cancelar, &QPushButton::clicked, &dialogo, &QDialog::reject);

    recargar();
    dialogo.exec();
    return eleccion;
}

std::optional<DatosNuevoMundo> pedir_nuevo_mundo(QWidget* padre, const GestorMundos& gestor) {
    QDialog dialogo(padre);
    dialogo.setWindowTitle("Nuevo mundo");
    dialogo.setMinimumWidth(420);
    QVBoxLayout* layout = new QVBoxLayout(&dialogo);

    QFormLayout* formulario = new QFormLayout;
    layout->addLayout(formulario);
    QLineEdit* nombre = new QLineEdit(&dialogo);
    nombre->setPlaceholderText("por ejemplo: mi_valle");
    nombre->setValidator(new QRegularExpressionValidator(
            QRegularExpression("[A-Za-z0-9_-]{0,40}"), nombre));
    formulario->addRow("Nombre del mundo:", nombre);

    const std::vector<std::string> existentes = gestor.listar();
    QRadioButton* copiar = new QRadioButton("Copiar un mundo existente (recomendado)", &dialogo);
    QComboBox* origen = new QComboBox(&dialogo);
    for (const std::string& existente: existentes) {
        origen->addItem(texto_de(existente));
    }
    QRadioButton* en_blanco = new QRadioButton(
            QString::fromUtf8("En blanco (hay que armar los 5 mapas desde cero)"), &dialogo);
    layout->addWidget(copiar);
    layout->addWidget(origen);
    layout->addWidget(en_blanco);
    copiar->setEnabled(!existentes.empty());
    origen->setEnabled(!existentes.empty());
    (existentes.empty() ? en_blanco : copiar)->setChecked(true);
    QObject::connect(copiar, &QRadioButton::toggled, origen, &QComboBox::setEnabled);

    QHBoxLayout* botones = new QHBoxLayout;
    layout->addLayout(botones);
    QPushButton* boton_crear = new QPushButton("Crear", &dialogo);
    QPushButton* boton_cancelar = new QPushButton("Cancelar", &dialogo);
    botones->addStretch();
    botones->addWidget(boton_crear);
    botones->addWidget(boton_cancelar);
    boton_crear->setDefault(true);

    QObject::connect(boton_crear, &QPushButton::clicked, &dialogo, [&]() {
        const std::string elegido = nombre->text().toStdString();
        try {
            GestorMundos::validar_nombre(elegido);
        } catch (const std::exception& error) {
            QMessageBox::warning(&dialogo, QString::fromUtf8("Nombre inválido"),
                                 texto_de(error.what()));
            return;
        }
        if (gestor.existe(elegido)) {
            QMessageBox::warning(&dialogo, "Nombre repetido",
                                 QString::fromUtf8("Ya existe un mundo llamado '%1'.")
                                         .arg(texto_de(elegido)));
            return;
        }
        dialogo.accept();
    });
    QObject::connect(boton_cancelar, &QPushButton::clicked, &dialogo, &QDialog::reject);

    if (dialogo.exec() != QDialog::Accepted) {
        return std::nullopt;
    }
    DatosNuevoMundo datos;
    datos.nombre = nombre->text().toStdString();
    if (copiar->isChecked()) {
        datos.copiar_de = origen->currentText().toStdString();
    }
    return datos;
}
