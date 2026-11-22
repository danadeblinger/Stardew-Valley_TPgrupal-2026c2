#ifndef PANTALLA_TITULO_H
#define PANTALLA_TITULO_H

#include <queue>
#include <vector>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QString>
#include <QWidget>

#include "pantalla.h"
#include "servicio_lobby.h"

enum class EstadoBoton { NORMAL, HOVER, PRESS };

struct SpritesBoton {
    QPixmap normal;
    QPixmap hover;
    QPixmap press;
};

struct Boton {
    QPushButton* widget;
    SpritesBoton sprites;
    EstadoBoton estado;
};

class PantallaTitulo: public Pantalla {
private:
    ServicioLobby& lobby;

    QWidget ventana;
    QSize tamanio_ventana;
    QPixmap imagen_fondo_original;

    QPixmap imagen_logo;
    Boton boton_nueva;
    Boton boton_cargar;
    Boton boton_unirse;
    Boton boton_salir;

    TipoPantalla siguiente = TipoPantalla::NINGUNA;

    QPixmap cargar_pixmap(const QString& ruta) const;
    Boton crear_boton(const QString& nombre);
    void actualizar_estado_boton(Boton& boton);
    void aplicar_fondo();
    void actualizar_botones();

public:
    explicit PantallaTitulo(ServicioLobby& lobby);

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void dibujar() override;
};

#endif
