#ifndef PANTALLA_TITULO_H
#define PANTALLA_TITULO_H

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

class PantallaTitulo: public PantallaQT {
private:
    ServicioLobby& lobby;

    static constexpr int ancho_boton = 224;
    static constexpr int alto_boton = 128;
    static constexpr int margen = 40;

    QPixmap imagen_logo;
    Boton boton_nueva;
    Boton boton_cargar;
    Boton boton_unirse;
    Boton boton_salir;

    Boton crear_boton(const QString& nombre, const QSize tamanio);

    void actualizar_boton(Boton& boton);

    void actualizar_botones();

public:
    PantallaTitulo(ServicioLobby& lobby);

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void dibujar() override;
};

#endif
