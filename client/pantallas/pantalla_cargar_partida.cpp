#include "pantalla_cargar_partida.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>
#include <exception>
#include <string>

PantallaCargarPartida::PantallaCargarPartida(ServicioLobby& _lobby): PantallaQT(), lobby(_lobby) {
    QVBoxLayout* layout_principal = this->crear_contenedor_principal();

    //======================================================================

    QHBoxLayout* primer_apartado = new QHBoxLayout();
    layout_principal->addLayout(primer_apartado, 3);
    primer_apartado->setSpacing(20);

    QVBoxLayout* layout_nombre = new QVBoxLayout();
    primer_apartado->addLayout(layout_nombre, 4);

    QLabel* leyenda_nombre = new QLabel("Nombre: ");
    layout_nombre->addWidget(leyenda_nombre);

    this->campo_nombre = new QLineEdit();
    layout_nombre->addWidget(this->campo_nombre);

    layout_nombre->addStretch();

    QPushButton* buscar_partidas = new QPushButton("Buscar partidas");
    primer_apartado->addWidget(buscar_partidas, 1);

    //======================================================================

    QScrollArea* area_partidas = new QScrollArea();
    layout_principal->addWidget(area_partidas, 6);
    area_partidas->setWidgetResizable(true);
    area_partidas->setObjectName("area_partidas");

    QWidget* contenido = new QWidget();
    area_partidas->setWidget(contenido);
    contenido->setAutoFillBackground(false);
    contenido->setObjectName("contenido_partidas");

    this->layout_partidas = new QVBoxLayout(contenido);
    this->layout_partidas->setAlignment(Qt::AlignTop);

    QObject::connect(buscar_partidas, &QPushButton::clicked, &(this->ventana),
                     [this]() { this->buscar_partidas(); });

    //======================================================================
    QHBoxLayout* cuarto_apartado = new QHBoxLayout;
    layout_principal->addLayout(cuarto_apartado, 1);

    QPushButton* boton_volver = new QPushButton("Volver");
    cuarto_apartado->addWidget(boton_volver, 0, Qt::AlignBottom);
    cuarto_apartado->addStretch();

    QObject::connect(boton_volver, &QPushButton::clicked, &(this->ventana),
                     [this]() { this->siguiente = TipoPantalla::TITULO; });
    //======================================================================

    this->ventana.show();
}

void PantallaCargarPartida::buscar_partidas() {
    const std::string nombre = this->campo_nombre->text().trimmed().toStdString();
    if (nombre.empty())
        return;

    try {
        const RespuestaLobby respuesta = this->lobby.listar_partidas(nombre);
        if (!respuesta.exito) {
            QMessageBox::warning(&(this->ventana), "Error", "No se pudieron listar las partidas");
            return;
        }
        this->partidas = respuesta.partidas;
        this->refrescar_lista();
    } catch (const std::exception& e) {
        QMessageBox::critical(&(this->ventana), "Error", e.what());
    }
}

void PantallaCargarPartida::limpiar_lista() {
    while (QLayoutItem* item = this->layout_partidas->takeAt(0)) {
        if (QWidget* w = item->widget())
            w->deleteLater();
        delete item;
    }
}

void PantallaCargarPartida::refrescar_lista() {
    this->limpiar_lista();

    const std::string nombre_personaje = this->campo_nombre->text().trimmed().toStdString();

    for (const InfoPartida& p: this->partidas) {
        QString texto = QString::fromStdString(p.nombre);
        if (p.es_multiplayer) {
            texto += QString(" (%1/%2)").arg(p.jugadores_actuales).arg(p.max_jugadores);
        }
        QPushButton* boton = new QPushButton(texto);
        this->layout_partidas->addWidget(boton);

        QObject::connect(boton, &QPushButton::clicked, &(this->ventana),
                         [this, id_partida = p.id, nombre_partida = p.nombre, nombre_personaje]() {
                             try {
                                 const RespuestaLobby r = this->lobby.retomar_partida(
                                         id_partida, nombre_partida, nombre_personaje);
                                 if (!r.exito)
                                     return;
                                 this->lobby.comenzar_partida(r);
                                 this->siguiente = TipoPantalla::JUEGO;
                             } catch (const std::exception& e) {
                                 QMessageBox::critical(&(this->ventana), "Error", e.what());
                             }
                         });
    }
}

TipoPantalla PantallaCargarPartida::pedido_cambio_pantalla() const { return this->siguiente; }

std::vector<AccionCliente> PantallaCargarPartida::actualizar(std::queue<MensajeServidor>) {
    if (this->siguiente == TipoPantalla::NINGUNA) {
        if (!this->ventana.isVisible()) {
            this->siguiente = TipoPantalla::SALIR;
        } else {
            this->aplicar_fondo();
        }
    }
    return {};
}

void PantallaCargarPartida::dibujar() {}
