#include "pantalla_crear_partida.h"

#include <exception>
#include <string>

#include "QLabelConRatio.h"
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QSize>
#include <QMessageBox>

#include "client/servicio_lobby.h"

PantallaCrearPartida::PantallaCrearPartida(ServicioLobby& _lobby):
    PantallaQT(),
    lobby(_lobby)
{
    this->ventana.setWindowTitle(this->NOMBRE_VENTANA);
    this->ventana.resize(this->ANCHO_VENTANA, this->ALTO_VENTANA);
    this->aplicar_fondo();

    QHBoxLayout* layout_ventana = new QHBoxLayout(&(this->ventana));
    layout_ventana->setContentsMargins(0, 30, 0, 30);
    
    layout_ventana->addStretch(1);
    QLabel* contenedor_principal = new QLabel();
    layout_ventana->addWidget(contenedor_principal, 3);
    contenedor_principal->setObjectName("contenedor");
    layout_ventana->addStretch(1);

    QVBoxLayout* layout_principal = new QVBoxLayout(contenedor_principal);
    layout_principal->setContentsMargins(20, 20, 20, 20);
    layout_principal->setSpacing(15);

    //======================================================================

    QHBoxLayout* primer_apartado = new QHBoxLayout;
    layout_principal->addLayout(primer_apartado, 3);
    primer_apartado->setSpacing(20);

    QVBoxLayout* layout_nombre = new QVBoxLayout;
    primer_apartado->addLayout(layout_nombre, 4);

    QLabel* leyenda_nombre = new QLabel("Nombre: ");
    layout_nombre->addWidget(leyenda_nombre);

    QLineEdit* campo_nombre = new QLineEdit;
    layout_nombre->addWidget(campo_nombre);

    layout_nombre->addStretch();

    QLabelConRatio* imagen_personaje = new QLabelConRatio(QSize(1, 1));
    primer_apartado->addWidget(imagen_personaje, 1, Qt::AlignTop);
    imagen_personaje->setObjectName("imagen_personaje");
    const QPixmap hoja = this->cargar_imagen(
        QString(RutasPantallas::RUTA_BASE) + "Personalizacion/fondo_personaje_personalizado_dia.png");
    imagen_personaje->setPixmap(hoja.copy(0, 0, hoja.width(), hoja.height()));
    imagen_personaje->setScaledContents(true);

    //======================================================================
    QHBoxLayout* segundo_apartado = new QHBoxLayout;
    layout_principal->addLayout(segundo_apartado, 3);

    QLabel* placeholdier1 = new QLabel();
    segundo_apartado->addWidget(placeholdier1);
    placeholdier1->setText("placeholdier");
    //======================================================================
    QHBoxLayout* tercer_apartado = new QHBoxLayout;
    layout_principal->addLayout(tercer_apartado, 3);

    QVBoxLayout* layout_granja = new QVBoxLayout;
    tercer_apartado->addLayout(layout_granja);

    QLabel* leyenda_granja = new QLabel("Nombre de la granja:");
    layout_granja->addWidget(leyenda_granja);

    QLineEdit* campo_granja = new QLineEdit;
    layout_granja->addWidget(campo_granja);

    layout_granja->addStretch();
    //======================================================================
    QHBoxLayout* cuarto_apartado = new QHBoxLayout;
    layout_principal->addLayout(cuarto_apartado, 1);

    this->boton_volver = new QPushButton("Volver");
    cuarto_apartado->addWidget(this->boton_volver, 0, Qt::AlignBottom);
    cuarto_apartado->addStretch();
    this->boton_crear = new QPushButton("Crear partida");
    cuarto_apartado->addWidget(this->boton_crear, 0, Qt::AlignBottom);

    QObject::connect(
        this->boton_volver, &QPushButton::clicked, &(this->ventana),
        [this]() {
            this->siguiente = TipoPantalla::TITULO;
    });

    //provisional
    constexpr std::uint8_t MAX_JUGADORES = 4;

    QObject::connect(
        this->boton_crear, &QPushButton::clicked, &(this->ventana),
        [this, campo_nombre, campo_granja]() {
            const std::string nombre_personaje =
                campo_nombre->text().trimmed().toStdString();
            const std::string nombre_partida =
                campo_granja->text().trimmed().toStdString();
            if (nombre_personaje.empty() || nombre_partida.empty()) return;

            try {
                const RespuestaLobby respuesta = this->lobby.crear_partida(
                    nombre_partida, nombre_personaje, MAX_JUGADORES);
                if (!respuesta.exito) {
                    QMessageBox::warning(&(this->ventana), "Error",
                        QString::fromUtf8(MSG_ERROR_CREAR_PARTIDA));
                    return;
                }
                this->lobby.comenzar_partida(respuesta);
                this->siguiente = TipoPantalla::JUEGO;
            } catch (const std::exception& e) {
                QMessageBox::critical(&(this->ventana), "Error", e.what());
            }
    });
    //======================================================================
    this->ventana.show();
}

TipoPantalla PantallaCrearPartida::pedido_cambio_pantalla() const { return this->siguiente; }

std::vector<AccionCliente> PantallaCrearPartida::actualizar(
    std::queue<MensajeServidor>)
{
    if (this->siguiente == TipoPantalla::NINGUNA) {
        if (!this->ventana.isVisible()) {
            this->siguiente = TipoPantalla::SALIR;
        } else {
            this->aplicar_fondo();
        }
    }
    return {};
}

void PantallaCrearPartida::dibujar() {}
