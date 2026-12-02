#ifndef PANTALLA_UNIRSE_A_PARTIDA_H
#define PANTALLA_UNIRSE_A_PARTIDA_H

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

class PantallaUnirseAPartida: public PantallaQT {
private:
    ServicioLobby& lobby;

    QPushButton* boton_volver;
    QPushButton* boton_unirse;

public:
    explicit PantallaUnirseAPartida(ServicioLobby& lobby);

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void dibujar() override;
};

#endif
