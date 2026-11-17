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

namespace RutasTitulo {
static constexpr const char* base = "client/Assets/PantallaLobby/";

static constexpr const char* fondo = "fondo_pantalla_principal.png";

static constexpr const char* logo = "Logo.png";

static constexpr const char* btn_nueva = "btn_nueva_partida";
static constexpr const char* btn_cargar = "btn_cargar_partida";
static constexpr const char* btn_unirse = "btn_unirse_codigo";
static constexpr const char* btn_salir = "btn_salir";

static constexpr const char* normal = ".png";
static constexpr const char* hover = "_hover.png";
static constexpr const char* press = "_press.png";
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

class PantallaTitulo: public Pantalla {
private:
    static constexpr int ancho_inicial_ventana = 800;
    static constexpr int alto_inicial_ventana = 600;
    static constexpr int margen = 40;

    QWidget ventana;
    QSize tamanio_ventana;
    QPixmap imagen_fondo_original;

    QPixmap imagen_logo;
    Boton boton_nueva;
    Boton boton_cargar;
    Boton boton_unirse;
    Boton boton_salir;

    TipoPantalla siguiente = TipoPantalla::NINGUNA;

    static QPixmap cargar_pixmap(const QString& ruta);
    Boton crear_boton(const QString& nombre);
    void actualizar_estado_boton(Boton& boton);
    void aplicar_fondo();
    void actualizar_botones();

public:
    PantallaTitulo();

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void dibujar() override;
};

#endif
