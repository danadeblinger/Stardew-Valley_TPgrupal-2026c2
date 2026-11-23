#ifndef PANTALLA_UNIRSE_A_PARTIDA_H
#define PANTALLA_UNIRSE_A_PARTIDA_H

#include <queue>
#include <vector>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QString>
#include <QWidget>

#include "client/pantalla.h"
#include "pantalla_qt.h"
#include "client/servicio_lobby.h"

class PantallaUnirseAPartida: public PantallaQT {
private:
    ServicioLobby& lobby;

    QPushButton* boton_volver;
    QPushButton* boton_unirse;
public:
    PantallaUnirseAPartida(ServicioLobby& lobby);

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void dibujar() override;
};

#endif