#ifndef PANTALLA_TITULO_H
#define PANTALLA_TITULO_H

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

namespace RutasTitulo {
static constexpr const char* RUTA_BASE = "client/Assets/PantallaLobby/";

static constexpr const char* RUTA_LOGO = "Logo.png";

static constexpr const char* RUTA_BTN_NUEVA = "btn_nueva_partida";
static constexpr const char* RUTA_BTN_CARGAR = "btn_cargar_partida";
static constexpr const char* RUTA_BTN_UNIRSE = "btn_unirse_codigo";
static constexpr const char* RUTA_BTN_SALIR = "btn_salir";

static constexpr const char* BTN_NORMAL = ".png";
static constexpr const char* BTN_HOVER = "_hover.png";
static constexpr const char* BTN_PRESS = "_press.png";
}  // namespace RutasTitulo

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
    explicit PantallaTitulo(ServicioLobby& lobby);

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void dibujar() override;
};

#endif
