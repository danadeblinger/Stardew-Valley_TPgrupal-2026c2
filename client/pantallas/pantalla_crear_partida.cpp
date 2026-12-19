#include "pantalla_crear_partida.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QVBoxLayout>
#include <exception>
#include <string>

#include "QLabelConRatio.h"
#include "client/servicio_lobby.h"

PantallaCrearPartida::PantallaCrearPartida(ServicioLobby& _lobby): PantallaQT(), lobby(_lobby) {
    QVBoxLayout* layout_principal = this->crear_contenedor_principal();
    QLineEdit* campo_nombre = this->apartado_nombre_e_imagen_personje(layout_principal, 3);
    this->apartado_personalizacion_de_personaje(layout_principal, 3);
    QLineEdit* campo_granja = this->apartado_personalizacion_de_granja(layout_principal, 0);

    //======================================================================
    // Mundo: se elige con las flechas, igual que el peinado y la ropa
    QHBoxLayout* apartado_mundo = new QHBoxLayout;
    layout_principal->addLayout(apartado_mundo);
    QLabel* etiqueta_mundo = new QLabel("Mundo:");
    etiqueta_mundo->setMinimumWidth(85);
    apartado_mundo->addWidget(etiqueta_mundo);

    // El combo solo guarda la lista de mundos y cual esta elegido, no se muestra
    this->selector_mundo = new QComboBox(&(this->ventana));
    this->selector_mundo->setVisible(false);
    this->cargar_mundos();

    QPushButton* mundo_anterior = new QPushButton(QString::fromUtf8("◀"));
    QLabel* nombre_mundo = new QLabel(this->selector_mundo->currentText());
    nombre_mundo->setObjectName("nombre_opcion");
    nombre_mundo->setAlignment(Qt::AlignCenter);
    QPushButton* mundo_siguiente = new QPushButton(QString::fromUtf8("▶"));
    apartado_mundo->addWidget(mundo_anterior);
    apartado_mundo->addWidget(nombre_mundo, 1);
    apartado_mundo->addWidget(mundo_siguiente);

    const auto mover_mundo = [this, nombre_mundo](int paso) {
        const int cantidad = this->selector_mundo->count();
        if (cantidad == 0) {
            return;
        }
        const int actual = this->selector_mundo->currentIndex();
        this->selector_mundo->setCurrentIndex((actual + paso + cantidad) % cantidad);
        nombre_mundo->setText(this->selector_mundo->currentText());
    };
    QObject::connect(mundo_anterior, &QPushButton::clicked, &(this->ventana),
                     [mover_mundo]() { mover_mundo(-1); });
    QObject::connect(mundo_siguiente, &QPushButton::clicked, &(this->ventana),
                     [mover_mundo]() { mover_mundo(1); });

    layout_principal->addStretch(1);

    //======================================================================
    QHBoxLayout* cuarto_apartado = new QHBoxLayout;
    layout_principal->addLayout(cuarto_apartado);
    this->boton_volver = new QPushButton("Volver");
    cuarto_apartado->addWidget(this->boton_volver, 0, Qt::AlignBottom);
    cuarto_apartado->addStretch();
    this->boton_crear = new QPushButton("Crear partida");
    cuarto_apartado->addWidget(this->boton_crear, 0, Qt::AlignBottom);

    QObject::connect(this->boton_volver, &QPushButton::clicked, &(this->ventana),
                     [this]() { this->siguiente = TipoPantalla::TITULO; });

    // provisional
    constexpr std::uint8_t MAX_JUGADORES = 4;
    QObject::connect(
            this->boton_crear, &QPushButton::clicked, &(this->ventana),
            [this, campo_nombre, campo_granja]() {
                const std::string nombre_personaje = campo_nombre->text().trimmed().toStdString();
                const std::string nombre_partida = campo_granja->text().trimmed().toStdString();
                const std::string nombre_mundo = this->selector_mundo->currentText().toStdString();
                if (nombre_personaje.empty() || nombre_partida.empty() || nombre_mundo.empty())
                    return;
                try {
                    const RespuestaLobby respuesta = this->lobby.crear_partida(
                            nombre_partida, nombre_personaje, this->estilo_elegido, MAX_JUGADORES,
                            nombre_mundo, this->ropa_elegida);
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

void PantallaCrearPartida::cargar_mundos() {
    try {
        for (const std::string& mundo: this->lobby.listar_mundos()) {
            this->selector_mundo->addItem(QString::fromStdString(mundo));
        }
    } catch (const std::exception& e) {
        QMessageBox::critical(&(this->ventana), "Error", e.what());
    }
}

TipoPantalla PantallaCrearPartida::pedido_cambio_pantalla() const { return this->siguiente; }

std::vector<AccionCliente> PantallaCrearPartida::actualizar(std::queue<MensajeServidor>) {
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
