#include "pantalla_cargar_partida.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QString>
#include <QVBoxLayout>
#include <exception>
#include <string>

PantallaCargarPartida::PantallaCargarPartida(ServicioLobby& _lobby): PantallaQT(), lobby(_lobby) {
    QVBoxLayout* layout_principal = this->crear_contenedor_principal();

    // Arriba: nombre del personaje y boton de busqueda
    QHBoxLayout* primer_apartado = new QHBoxLayout();
    layout_principal->addLayout(primer_apartado);
    primer_apartado->setSpacing(15);

    QVBoxLayout* layout_nombre = new QVBoxLayout();
    primer_apartado->addLayout(layout_nombre, 1);
    layout_nombre->addWidget(new QLabel(QString::fromUtf8("Nombre del personaje:")));
    this->campo_nombre = new QLineEdit();
    layout_nombre->addWidget(this->campo_nombre);

    QPushButton* boton_buscar = new QPushButton("Buscar partidas");
    primer_apartado->addWidget(boton_buscar, 0, Qt::AlignBottom);

    // Centro: una tarjeta por partida
    QScrollArea* area_partidas = new QScrollArea();
    layout_principal->addWidget(area_partidas, 1);
    area_partidas->setWidgetResizable(true);
    area_partidas->setObjectName("area_partidas");
    area_partidas->setMinimumHeight(160);

    QWidget* contenido = new QWidget();
    area_partidas->setWidget(contenido);
    contenido->setAutoFillBackground(false);
    contenido->setObjectName("contenido_partidas");
    this->layout_partidas = new QVBoxLayout(contenido);
    this->layout_partidas->setAlignment(Qt::AlignTop);
    this->layout_partidas->setSpacing(10);

    QObject::connect(boton_buscar, &QPushButton::clicked, &(this->ventana),
                     [this]() { this->buscar_partidas(); });
    QObject::connect(this->campo_nombre, &QLineEdit::returnPressed, &(this->ventana),
                     [this]() { this->buscar_partidas(); });

    QHBoxLayout* cuarto_apartado = new QHBoxLayout;
    layout_principal->addLayout(cuarto_apartado);
    QPushButton* boton_volver = new QPushButton("Volver");
    cuarto_apartado->addWidget(boton_volver, 0, Qt::AlignBottom);
    cuarto_apartado->addStretch();
    QObject::connect(boton_volver, &QPushButton::clicked, &(this->ventana),
                     [this]() { this->siguiente = TipoPantalla::TITULO; });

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

    if (this->partidas.empty()) {
        QLabel* aviso =
                new QLabel(QString::fromUtf8("No hay partidas guardadas para este personaje."));
        aviso->setObjectName("aviso_vacio");
        aviso->setAlignment(Qt::AlignCenter);
        this->layout_partidas->addWidget(aviso);
        return;
    }

    for (const InfoPartida& p: this->partidas) {
        QFrame* tarjeta = new QFrame();
        tarjeta->setObjectName("tarjeta_partida");
        QHBoxLayout* fila = new QHBoxLayout(tarjeta);
        fila->setSpacing(15);

        // Imagen del personaje con el que se juega esa partida
        VistaPersonaje* vista =
                new VistaPersonaje(RutasLobby::RUTA_PERSONAJE_FONDO, p.estilo_pelo, p.ropa);
        vista->setFixedSize(90, 118);
        fila->addWidget(vista);

        QVBoxLayout* datos = new QVBoxLayout();
        fila->addLayout(datos, 1);
        QLabel* titulo = new QLabel(QString::fromStdString(p.nombre));
        titulo->setObjectName("titulo_partida");
        QLabel* personaje = new QLabel(QString::fromUtf8("Personaje: ") +
                                       QString::fromStdString(nombre_personaje));
        QString modo = QString::fromUtf8("Un jugador");
        if (p.es_multiplayer) {
            modo = QString::fromUtf8("Multijugador (%1/%2)")
                           .arg(p.jugadores_actuales)
                           .arg(p.max_jugadores);
        }
        datos->addWidget(titulo);
        datos->addWidget(personaje);
        datos->addWidget(new QLabel(modo));
        datos->addStretch();

        QPushButton* boton = new QPushButton("Jugar");
        fila->addWidget(boton, 0, Qt::AlignVCenter);
        this->layout_partidas->addWidget(tarjeta);

        QObject::connect(
                boton, &QPushButton::clicked, &(this->ventana),
                [this, id_partida = p.id, nombre_partida = p.nombre, nombre_personaje]() {
                    try {
                        const RespuestaLobby r = this->lobby.retomar_partida(
                                id_partida, nombre_partida, nombre_personaje);
                        if (!r.exito) {
                            QMessageBox::warning(&(this->ventana), "Error",
                                                 "No se pudo cargar la partida");
                            return;
                        }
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
