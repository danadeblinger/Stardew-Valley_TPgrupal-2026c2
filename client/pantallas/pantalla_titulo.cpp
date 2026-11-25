#include "pantalla_titulo.h"

#include <QCoreApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPalette>
#include <QPixmap>
#include <QSize>
#include <QVBoxLayout>
#include <stdexcept>

PantallaTitulo::PantallaTitulo(ServicioLobby& _lobby):
    PantallaQT(),
    lobby(_lobby),
    imagen_logo(cargar_imagen(
        QString(RutasPantallas::RUTA_BASE) + RutasPantallas::RUTA_LOGO)),
    boton_nueva(this->crear_boton(
        RutasPantallas::RUTA_BTN_NUEVA, QSize(this->ancho_boton, this->alto_boton))),
    boton_cargar(this->crear_boton(
        RutasPantallas::RUTA_BTN_CARGAR, QSize(this->ancho_boton, this->alto_boton))),
    boton_unirse(this->crear_boton(
        RutasPantallas::RUTA_BTN_UNIRSE, QSize(this->ancho_boton, this->alto_boton))),
    boton_salir(this->crear_boton(
        RutasPantallas::RUTA_BTN_SALIR, QSize(this->ancho_boton, this->alto_boton)))
{
    this->ventana.setWindowTitle(this->NOMBRE_VENTANA);
    this->ventana.resize(this->ANCHO_VENTANA, this->ALTO_VENTANA);
    this->aplicar_fondo();

    QLabel* logo = new QLabel(&(this->ventana));
    logo->setPixmap(this->imagen_logo);
    logo->setFixedSize(this->imagen_logo.size());

    QGridLayout* grilla = new QGridLayout;
    grilla->setHorizontalSpacing(60);
    grilla->setVerticalSpacing(40);
    grilla->addWidget(this->boton_nueva.widget, 0, 0);
    grilla->addWidget(this->boton_cargar.widget, 0, 1);
    grilla->addWidget(this->boton_unirse.widget, 1, 0);
    grilla->addWidget(this->boton_salir.widget, 1, 1);
    grilla->setAlignment(Qt::AlignHCenter);

    QVBoxLayout* layout_principal = new QVBoxLayout(&(this->ventana));
    layout_principal->setContentsMargins(this->margen, this->margen, this->margen, this->margen);
    layout_principal->addWidget(logo, 0, Qt::AlignHCenter);
    layout_principal->addStretch(1);
    layout_principal->addLayout(grilla);

    QObject::connect(this->boton_nueva.widget, &QPushButton::clicked, &(this->ventana),
        [this]() {
            //this->siguiente = TipoPantalla::NUEVA_PARTIDA;
            this->siguiente = TipoPantalla::CREAR_PARTIDA;
    });
    QObject::connect(this->boton_unirse.widget, &QPushButton::clicked, &(this->ventana),
        [this]() {
            //this->siguiente = TipoPantalla::UNIRSE_PARTIDA;
            this->siguiente = TipoPantalla::UNIRSE_A_PARTIDA;
    });
    QObject::connect(this->boton_cargar.widget, &QPushButton::clicked, &(this->ventana),
        [this]() {
            this->siguiente = TipoPantalla::CARGAR_PARTIDA;
    });
    QObject::connect(this->boton_salir.widget, &QPushButton::clicked, &(this->ventana),
        [this]() {
            this->siguiente = TipoPantalla::SALIR;
    });

    this->ventana.show();
}

Boton PantallaTitulo::crear_boton(const QString& nombre, const QSize tamanio) {
    const QString ruta_base = QString(RutasPantallas::RUTA_BASE) + nombre;
    SpritesBoton sprites{
        this->cargar_imagen(ruta_base + RutasPantallas::BTN_NORMAL),
        this->cargar_imagen(ruta_base + RutasPantallas::BTN_HOVER),
        this->cargar_imagen(ruta_base + RutasPantallas::BTN_PRESS),
    };

    QPushButton* widget = new QPushButton(&(this->ventana));
    widget->setFixedSize(tamanio);
    widget->setIcon(QIcon(sprites.normal));
    widget->setIconSize(tamanio);
    widget->setCursor(Qt::PointingHandCursor);

    //configuracion para una buena visual
    widget->setFlat(true);
    widget->setStyleSheet("QPushButton { background: transparent; border: none; padding: 0; }");

    return Boton{widget, std::move(sprites), EstadoBoton::NORMAL};
}

void PantallaTitulo::actualizar_boton(Boton& boton) {
    EstadoBoton estado = EstadoBoton::NORMAL;
    if (boton.widget->isDown()) {
        estado = EstadoBoton::PRESS;
    } else if (boton.widget->underMouse()) {
        estado = EstadoBoton::HOVER;
    }
    if (estado == boton.estado) {
        return;
    }
    boton.estado = estado;

    const QPixmap* sprite = &boton.sprites.normal;
    if (estado == EstadoBoton::HOVER) {
        sprite = &boton.sprites.hover;
    } else if (estado == EstadoBoton::PRESS) {
        sprite = &boton.sprites.press;
    }
    boton.widget->setIcon(QIcon(*sprite));
}


void PantallaTitulo::actualizar_botones() {
    this->actualizar_boton(this->boton_nueva);
    this->actualizar_boton(this->boton_cargar);
    this->actualizar_boton(this->boton_unirse);
    this->actualizar_boton(this->boton_salir);
}

TipoPantalla PantallaTitulo::pedido_cambio_pantalla() const { return this->siguiente; }

std::vector<AccionCliente> PantallaTitulo::actualizar(std::queue<MensajeServidor>) {
    if (this->siguiente == TipoPantalla::NINGUNA) {
        if (!this->ventana.isVisible()) {
            this->siguiente = TipoPantalla::SALIR;
        } else {
            this->aplicar_fondo();
            this->actualizar_botones();
        }
    }
    return {};
}

void PantallaTitulo::dibujar() {}
