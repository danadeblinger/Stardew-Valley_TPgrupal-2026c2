#include "pantalla_qt.h"

#include <stdexcept>
#include <utility>

#include <QFile>
#include <QLayout>
#include <QIODevice>
#include <QButtonGroup>
#include <QSize>
#include <QLabel>
#include <QPalette>
#include <QLineEdit>
#include <QPixmap>
#include <QString>
#include <QWidget>
#include <client/pantallas/QLabelConRatio.h>

PantallaQT::PantallaQT():
    imagen_fondo_original(QString(RutasLobby::RUTA_FONDO))
{
    this->ventana.setWindowTitle(this->NOMBRE_VENTANA);
    this->ventana.resize(this->ANCHO_VENTANA, this->ALTO_VENTANA);
    this->aplicar_fondo();

    QFontDatabase::addApplicationFont(QString(RutasLobby::RUTA_FUENTE));
    this->aplicar_estilo();
}

QVBoxLayout* PantallaQT::crear_contenedor_principal() {
    QHBoxLayout* layout_ventana = new QHBoxLayout(&(this->ventana));
    layout_ventana->setContentsMargins(30, 30, 30, 30);
    
    layout_ventana->addStretch(1);
    QLabel* contenedor_principal = new QLabel();
    layout_ventana->addWidget(contenedor_principal, 3);
    contenedor_principal->setObjectName("contenedor_principal");
    layout_ventana->addStretch(1);

    QVBoxLayout* layout_principal = new QVBoxLayout(contenedor_principal);
    layout_principal->setContentsMargins(20, 20, 20, 20);
    layout_principal->setSpacing(15);

    return layout_principal;
}

QLineEdit* PantallaQT::apartado_nombre_e_imagen_personje(QVBoxLayout* layout_principal, int peso) {
    QHBoxLayout* primer_apartado = new QHBoxLayout;
    layout_principal->addLayout(primer_apartado, peso);
    primer_apartado->setSpacing(20);

    QVBoxLayout* layout_nombre = new QVBoxLayout;
    primer_apartado->addLayout(layout_nombre, 4);

    QLabel* leyenda_nombre = new QLabel("Nombre: ");
    layout_nombre->addWidget(leyenda_nombre);

    QLineEdit* campo_nombre = new QLineEdit;
    layout_nombre->addWidget(campo_nombre);

    layout_nombre->addStretch();

    QLabelConRatio* imagen_personaje = new QLabelConRatio(QSize(2, 3));
    primer_apartado->addWidget(imagen_personaje, 1, Qt::AlignTop);
    imagen_personaje->setObjectName("imagen_personaje");
    const QPixmap hoja = this->cargar_imagen(RutasLobby::RUTA_PERSONAJE_FONDO);
    imagen_personaje->setPixmap(hoja.copy(0, 0, hoja.width(), hoja.height()));
    imagen_personaje->setScaledContents(true);

    return campo_nombre;
}

void PantallaQT::apartado_personalizacion_de_personaje(QVBoxLayout* layout_principal, int peso) {
    //layout_principal->addStretch(peso);
    QVBoxLayout* segundo_apartado = new QVBoxLayout;
    layout_principal->addLayout(segundo_apartado, peso);

    segundo_apartado->addWidget(new QLabel("Peinado:"));

    QHBoxLayout* fila_botones = new QHBoxLayout;
    segundo_apartado->addLayout(fila_botones);

    QButtonGroup* grupo = new QButtonGroup(&(this->ventana));
    grupo->setExclusive(true);

    for (int i = 0; i < CANTIDAD_ESTILOS_PELO; ++i) {
        QPushButton* boton = new QPushButton(QString::number(i + 1));
        boton->setCheckable(true);
        boton->setChecked(i == static_cast<int>(this->estilo_elegido));
        grupo->addButton(boton);
        fila_botones->addWidget(boton);

        QObject::connect(
            boton, &QPushButton::clicked, &(this->ventana),
            [this, i]() {
                this->estilo_elegido = static_cast<EstiloPelo>(i);
        });
    }

    segundo_apartado->addStretch();
}

QLineEdit* PantallaQT::apartado_personalizacion_de_granja(QVBoxLayout* layout_principal, int peso) {
    QHBoxLayout* tercer_apartado = new QHBoxLayout;
    layout_principal->addLayout(tercer_apartado, peso);

    QVBoxLayout* layout_granja = new QVBoxLayout;
    tercer_apartado->addLayout(layout_granja);

    QLabel* leyenda_granja = new QLabel("Nombre de la granja:");
    layout_granja->addWidget(leyenda_granja);

    QLineEdit* campo_granja = new QLineEdit;
    layout_granja->addWidget(campo_granja);

    layout_granja->addStretch();

    return campo_granja;
}

QPixmap PantallaQT::cargar_imagen(const QString& nombre) const {
    QPixmap pixmap(nombre);
    if (pixmap.isNull())
        throw std::runtime_error("No se pudo cargar la imagen: " + nombre.toStdString());
    return pixmap;
}

void PantallaQT::aplicar_fondo() {
    const QSize tamanio = this->ventana.size();
    if (tamanio == this->tamanio_ventana)
        return;
    this->tamanio_ventana = tamanio;

    QPixmap fondo = this->imagen_fondo_original.scaled(
        tamanio, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    fondo = fondo.copy(
        (fondo.width() - tamanio.width()) / 2,
        (fondo.height() - tamanio.height()) / 2,
        tamanio.width(), tamanio.height());

    QPalette paleta;
    paleta.setBrush(QPalette::Window, fondo);
    this->ventana.setPalette(paleta);
    this->ventana.setAutoFillBackground(true);
}

void PantallaQT::aplicar_estilo() {
    const QString ruta = RutasLobby::RUTA_ESTILO;
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        throw std::runtime_error(
            "No se pudo abrir el estilo: " + ruta.toStdString());
    this->ventana.setStyleSheet(QString::fromUtf8(archivo.readAll()));
}
