#ifndef PANTALLA_QT_H
#define PANTALLA_QT_H

#include <deque>
#include <queue>
#include <QSize>
#include <vector>
#include <QPixmap>
#include <QPushButton>
#include <QString>
#include <QWidget>
#include <QSize>

#include "client/pantalla.h"

namespace RutasPantallas {
    //ubicacion de los assets de lobby
    static constexpr const char* RUTA_BASE = "client/Assets/PantallaLobby/";

    static constexpr const char* RUTA_FONDO = "fondo_pantalla_principal.png";

    static constexpr const char* RUTA_LOGO = "Logo.png";

    static constexpr const char* RUTA_BTN_NUEVA = "btn_nueva_partida";
    static constexpr const char* RUTA_BTN_CARGAR = "btn_cargar_partida";
    static constexpr const char* RUTA_BTN_UNIRSE = "btn_unirse_codigo";
    static constexpr const char* RUTA_BTN_SALIR = "btn_salir";

    //sufijos para botones
    static constexpr const char* BTN_NORMAL = ".png";
    static constexpr const char* BTN_HOVER = "_hover.png";
    static constexpr const char* BTN_PRESS = "_press.png";

    static constexpr const char* RUTA_CONTENEDOR_PEQUENO = "contenedor_pequenio.png";
    static constexpr const char* RUTA_RECUADRO_TEXTO = "recuadro_texto_pequenio.png";
    static constexpr const char* RUTA_RECUADRO_CAMPO = "recuadro_campo_pequenio.png";

    static constexpr const char* RUTA_BTN_PEQUENIO_INGRESAR = "btn_pequenio_ingresar";
    static constexpr const char* RUTA_BTN_PEQUENIO_VOLVER = "btn_pequenio_volver";
}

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

class PantallaQT: public Pantalla {
protected:
    QWidget ventana;
    QSize tamanio_ventana;
    QPixmap imagen_fondo_original;

    TipoPantalla siguiente = TipoPantalla::NINGUNA;

    QPixmap cargar_imagen(const QString& nombre) const;

    void aplicar_fondo();

    PantallaQT():
        imagen_fondo_original(
            QString(RutasPantallas::RUTA_BASE) + RutasPantallas::RUTA_FONDO)
    {}
};

#endif
