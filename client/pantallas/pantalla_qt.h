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

namespace RutasLobby {
    static constexpr const char* RUTA_FUENTE =
        "client/Assets/Fuentes/fuente.ttf";
    static constexpr const char* RUTA_ESTILO =
        "client/Assets/PantallaLobby/estilo_lobby.css";
    static constexpr const char* RUTA_FONDO =
        "client/Assets/PantallaLobby/fondo_pantalla_principal.png";

    static constexpr const char* RUTA_PERSONAJE_FONDO =
        "client/Assets/PantallaLobby/Personalizacion/fondo_personaje_personalizado_dia.png";
}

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
        imagen_fondo_original(QString(RutasLobby::RUTA_FONDO))
    {
        QFontDatabase::addApplicationFont(QString(RutasLobby::RUTA_FUENTE));
        this->aplicar_estilo();
    }
};

#endif
