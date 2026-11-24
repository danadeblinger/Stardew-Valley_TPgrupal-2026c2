#ifndef PANTALLA_QT_H
#define PANTALLA_QT_H

#include <deque>
#include <queue>
#include <vector>

#include <QPixmap>
#include <QPushButton>
#include <QString>
#include <QWidget>
#include <QSize>
#include <QFontDatabase>

#include "client/pantalla.h"

namespace RutasPantallas {
    //ubicacion de los assets de lobby
    static constexpr const char* RUTA_BASE = "client/Assets/PantallaLobby/";

    static constexpr const char* RUTA_FONDO = "fondo_pantalla_principal.png";

    static constexpr const char* RUTA_FUENTE = "client/Assets/Fuentes/fuente.ttf";
    static constexpr const char* RUTA_ESTILO = "estilo_lobby.css";

    static constexpr const char* RUTA_LOGO = "Logo.png";

    static constexpr const char* RUTA_BTN_NUEVA = "btn_nueva_partida";
    static constexpr const char* RUTA_BTN_CARGAR = "btn_cargar_partida";
    static constexpr const char* RUTA_BTN_UNIRSE = "btn_unirse_codigo";
    static constexpr const char* RUTA_BTN_SALIR = "btn_salir";

    //sufijos para botones
    static constexpr const char* BTN_NORMAL = ".png";
    static constexpr const char* BTN_HOVER = "_hover.png";
    static constexpr const char* BTN_PRESS = "_press.png";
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
    void aplicar_estilo();

    PantallaQT():
        imagen_fondo_original(
            QString(RutasPantallas::RUTA_BASE) + RutasPantallas::RUTA_FONDO)
    {
        QFontDatabase::addApplicationFont(
            QString(RutasPantallas::RUTA_FUENTE));
        this->aplicar_estilo();
    }
};

#endif
