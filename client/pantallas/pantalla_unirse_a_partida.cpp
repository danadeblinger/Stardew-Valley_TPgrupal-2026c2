#include "pantalla_unirse_a_partida.h"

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

PantallaUnirseAPartida::PantallaUnirseAPartida(ServicioLobby& _lobby):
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
    //en "unirse a partida" no hay apartado para personalizar la granja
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

    QObject::connect(
        this->boton_volver, &QPushButton::clicked, &(this->ventana),
        [this]() {
            this->siguiente = TipoPantalla::TITULO;
    });

    QObject::connect(
        this->boton_unirse, &QPushButton::clicked, &(this->ventana),
        [this, campo_nombre, campo_codigo]() {
            const std::string nombre_personaje =
                campo_nombre->text().trimmed().toStdString();
            bool es_numero = false;
            const std::uint32_t codigo =
                campo_codigo->text().trimmed().toUInt(&es_numero);

            if (nombre_personaje.empty()) return;
            if (!es_numero) {
                QMessageBox::warning(&(this->ventana), "Error",
                    QString::fromUtf8(MSG_CODIGO_INVALIDO));
                return;
            }

            try {
                const RespuestaLobby respuesta =
                    this->lobby.unirse(codigo, nombre_personaje);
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

std::vector<AccionCliente> PantallaUnirseAPartida::actualizar(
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

void PantallaUnirseAPartida::dibujar() {}
