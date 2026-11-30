#ifndef PANTALLA_QT_H
#define PANTALLA_QT_H

#include <deque>
#include <queue>
#include <vector>

#include <QPixmap>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLineEdit>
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
    EstiloPelo estilo_elegido;

    QPixmap cargar_imagen(const QString& nombre) const;
    void aplicar_fondo();
    void aplicar_estilo();

    QVBoxLayout* crear_contenedor_principal();
    QLineEdit* apartado_nombre_e_imagen_personje(QVBoxLayout* layout_principal, int peso);
    void apartado_personalizacion_de_personaje(QVBoxLayout* layout_principal, int peso);
    QLineEdit* apartado_personalizacion_de_granja(QVBoxLayout* layout_principal, int peso);

    explicit PantallaQT();
};

#endif
