#ifndef PANTALLA_CREAR_PARTIDA_H
#define PANTALLA_CREAR_PARTIDA_H

#include <queue>
#include <vector>
#include <QPixmap>
#include <QComboBox>
#include <QPushButton>
#include <QSize>
#include <QString>
#include <QWidget>

#include "client/pantalla.h"
#include "pantalla_qt.h"
#include "client/servicio_lobby.h"

class PantallaCrearPartida: public PantallaQT {
private:
    ServicioLobby& lobby;

    QComboBox* selector_mundo;
    QPushButton* boton_volver;
    QPushButton* boton_crear;
    void cargar_mundos();
public:
    PantallaCrearPartida(ServicioLobby& lobby);

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void dibujar() override;
};

#endif