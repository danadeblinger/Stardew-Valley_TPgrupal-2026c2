#include "pantalla_unirse_a_partida.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPixmap>
#include <QSize>
#include <QVBoxLayout>
#include <exception>
#include <string>

#include "client/servicio_lobby.h"

#include "QLabelConRatio.h"

PantallaUnirseAPartida::PantallaUnirseAPartida(ServicioLobby& _lobby): PantallaQT(), lobby(_lobby) {
    QVBoxLayout* layout_principal = this->crear_contenedor_principal();

    QLineEdit* campo_nombre = this->apartado_nombre_e_imagen_personje(layout_principal, 3);
    this->apartado_personalizacion_de_personaje(layout_principal, 3);
    layout_principal->addStretch(3);
    //======================================================================
    QHBoxLayout* cuarto_apartado = new QHBoxLayout;
    layout_principal->addLayout(cuarto_apartado, 1);

    this->boton_volver = new QPushButton("Volver");
    cuarto_apartado->addWidget(this->boton_volver, 0, Qt::AlignBottom);

    QLineEdit* campo_codigo = new QLineEdit;
    campo_codigo->setPlaceholderText("Código de invitación");
    cuarto_apartado->addWidget(campo_codigo, 1, Qt::AlignBottom);

    this->boton_unirse = new QPushButton("Unirse");
    cuarto_apartado->addWidget(this->boton_unirse, 0, Qt::AlignBottom);

    QObject::connect(this->boton_volver, &QPushButton::clicked, &(this->ventana),
                     [this]() { this->siguiente = TipoPantalla::TITULO; });

    QObject::connect(
            this->boton_unirse, &QPushButton::clicked, &(this->ventana),
            [this, campo_nombre, campo_codigo]() {
                const std::string nombre_personaje = campo_nombre->text().trimmed().toStdString();
                bool es_numero = false;
                const std::uint32_t codigo = campo_codigo->text().trimmed().toUInt(&es_numero);

                if (nombre_personaje.empty())
                    return;
                if (!es_numero) {
                    QMessageBox::warning(&(this->ventana), "Error",
                                         QString::fromUtf8(MSG_CODIGO_INVALIDO));
                    return;
                }

                try {
                    const RespuestaLobby respuesta = this->lobby.unirse(
                            codigo, nombre_personaje, this->estilo_elegido, this->ropa_elegida);
                    if (!respuesta.exito) {
                        QMessageBox::warning(&(this->ventana), "Error",
                                             QString::fromUtf8(MSG_ERROR_UNIRSE_PARTIDA));
                        return;
                    }
                    this->lobby.comenzar_partida(respuesta);
                    this->siguiente = TipoPantalla::JUEGO;
                } catch (const std::exception& e) {
                    QMessageBox::critical(&(this->ventana), "Error", e.what());
                }
            });
    //======================================================================

    QString estilo;

    this->ventana.show();
}

TipoPantalla PantallaUnirseAPartida::pedido_cambio_pantalla() const { return this->siguiente; }

std::vector<AccionCliente> PantallaUnirseAPartida::actualizar(std::queue<MensajeServidor>) {
    if (this->siguiente == TipoPantalla::NINGUNA) {
        if (!this->ventana.isVisible()) {
            this->siguiente = TipoPantalla::SALIR;
        } else {
            this->aplicar_fondo();
        }
    }
    return {};
}

void PantallaUnirseAPartida::dibujar() {}
