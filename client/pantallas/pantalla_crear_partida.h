#ifndef PANTALLA_CREAR_PARTIDA_H
#define PANTALLA_CREAR_PARTIDA_H

#include <QComboBox>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QString>
#include <QWidget>
#include <queue>
#include <vector>

#include "client/pantalla.h"
#include "client/servicio_lobby.h"

#include "pantalla_qt.h"

class PantallaCrearPartida: public PantallaQT {
private:
    ServicioLobby& lobby;

    QComboBox* selector_mundo;
    QPushButton* boton_volver;
    QPushButton* boton_crear;
    void cargar_mundos();

public:
    explicit PantallaCrearPartida(ServicioLobby& lobby);

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void dibujar() override;
};

#endif
