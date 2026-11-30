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
    QVBoxLayout* layout_principal = this->crear_contenedor_principal();

    QLineEdit* campo_nombre = this->apartado_nombre_e_imagen_personje(layout_principal, 3);
    this->apartado_personalizacion_de_personaje(layout_principal, 3);
    QLineEdit* campo_granja = this->apartado_personalizacion_de_granja(layout_principal, 3);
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
                    nombre_partida, nombre_personaje, this->estilo_elegido, MAX_JUGADORES);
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
