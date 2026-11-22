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
#include <utility>

#include "common/common_constantes.h"

QPixmap PantallaTitulo::cargar_pixmap(const QString& ruta) const {
    QPixmap pixmap(ruta);
    if (pixmap.isNull())
        throw std::runtime_error("No se pudo cargar la imagen: " + ruta.toStdString());
    return pixmap;
}

PantallaTitulo::PantallaTitulo(ServicioLobby& lobby):
    lobby(lobby),
    imagen_fondo_original(cargar_pixmap(QString(RUTA_PANTALLA_TITULO) + ARCHIVO_FONDO_TITULO)),
    imagen_logo(cargar_pixmap(QString(RUTA_PANTALLA_TITULO) + ARCHIVO_LOGO_TITULO)),
    boton_nueva(this->crear_boton(BOTON_NUEVA_PARTIDA)),
    boton_cargar(this->crear_boton(BOTON_CARGAR_PARTIDA)),
    boton_unirse(this->crear_boton(BOTON_UNIRSE_CODIGO)),
    boton_salir(this->crear_boton(BOTON_SALIR)) {
    this->ventana.setWindowTitle(NOMBRE_VENTANA);
    this->ventana.resize(TITULO_ANCHO_VENTANA, TITULO_ALTO_VENTANA);
    this->aplicar_fondo();

    QLabel* logo = new QLabel(&(this->ventana));
    logo->setPixmap(this->imagen_logo);
    logo->setFixedSize(this->imagen_logo.size());

    QGridLayout* grilla = new QGridLayout;
    grilla->setHorizontalSpacing(TITULO_SEPARACION_HORIZONTAL);
    grilla->setVerticalSpacing(TITULO_SEPARACION_VERTICAL);
    grilla->addWidget(this->boton_nueva.widget, 0, 0);
    grilla->addWidget(this->boton_cargar.widget, 0, 1);
    grilla->addWidget(this->boton_unirse.widget, 1, 0);
    grilla->addWidget(this->boton_salir.widget, 1, 1);
    grilla->setAlignment(Qt::AlignHCenter);

    QVBoxLayout* layout_principal = new QVBoxLayout(&(this->ventana));
    layout_principal->setContentsMargins(TITULO_MARGEN, TITULO_MARGEN, TITULO_MARGEN, TITULO_MARGEN);
    layout_principal->addWidget(logo, 0, Qt::AlignHCenter);
    layout_principal->addStretch(1);
    layout_principal->addLayout(grilla);

    QObject::connect(this->boton_nueva.widget, &QPushButton::clicked, &(this->ventana),
                     [this]() { this->siguiente = TipoPantalla::NUEVA_PARTIDA; });
    QObject::connect(this->boton_unirse.widget, &QPushButton::clicked, &(this->ventana),
                     [this]() { this->siguiente = TipoPantalla::UNIRSE_PARTIDA; });
    QObject::connect(this->boton_salir.widget, &QPushButton::clicked, &(this->ventana),
                     [this]() { this->siguiente = TipoPantalla::SALIR; });

    this->ventana.show();
}

Boton PantallaTitulo::crear_boton(const QString& nombre) {
    const QString ruta_base = QString(RUTA_PANTALLA_TITULO) + nombre;
    SpritesBoton sprites{
        cargar_pixmap(ruta_base + SUFIJO_BOTON_NORMAL),
        cargar_pixmap(ruta_base + SUFIJO_BOTON_HOVER),
        cargar_pixmap(ruta_base + SUFIJO_BOTON_PRESS),
    };

    QPushButton* widget = new QPushButton(&(this->ventana));
    widget->setFixedSize(sprites.normal.size());
    widget->setIcon(QIcon(sprites.normal));
    widget->setIconSize(sprites.normal.size());
    widget->setCursor(Qt::PointingHandCursor);
    widget->setFlat(true);
    widget->setStyleSheet("QPushButton { background: transparent; border: none; padding: 0; }");

    return Boton{widget, std::move(sprites), EstadoBoton::NORMAL};
}

void PantallaTitulo::aplicar_fondo() {
    const QSize tamanio = this->ventana.size();
    if (tamanio == this->tamanio_ventana)
        return;
    this->tamanio_ventana = tamanio;

    QPixmap fondo = this->imagen_fondo_original.scaled(tamanio, Qt::KeepAspectRatioByExpanding,
                                                       Qt::SmoothTransformation);
    fondo = fondo.copy((fondo.width() - tamanio.width()) / 2,
                       (fondo.height() - tamanio.height()) / 2, tamanio.width(), tamanio.height());

    QPalette paleta;
    paleta.setBrush(QPalette::Window, fondo);
    this->ventana.setPalette(paleta);
    this->ventana.setAutoFillBackground(true);
}

void PantallaTitulo::actualizar_estado_boton(Boton& boton) {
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
    this->actualizar_estado_boton(this->boton_nueva);
    this->actualizar_estado_boton(this->boton_cargar);
    this->actualizar_estado_boton(this->boton_unirse);
    this->actualizar_estado_boton(this->boton_salir);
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
