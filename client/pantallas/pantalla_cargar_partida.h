#ifndef PANTALLA_CARGAR_PARTIDA_H
#define PANTALLA_CARGAR_PARTIDA_H

#include <queue>
#include <vector>
#include <QPixmap>
#include <QLineEdit>
#include <QVBoxLayout>
#include "client/pantalla.h"
#include "pantalla_qt.h"
#include "client/servicio_lobby.h"

struct Partida {
    std::string nombre_partida;
    std::string nombre_personaje;
    bool es_multiplayer;
};

class PantallaCargarPartida: public PantallaQT {
private:
    ServicioLobby& lobby;

    std::vector<InfoPartida> partidas;
    QVBoxLayout* layout_partidas;
    QLineEdit* campo_nombre;

    void buscar_partidas();
    void limpiar_lista();
    void refrescar_lista();
public:
    PantallaCargarPartida(ServicioLobby& lobby);

    TipoPantalla pedido_cambio_pantalla() const override;
    std::vector<AccionCliente> actualizar(std::queue<MensajeServidor> mensajes) override;
    void dibujar() override;
};

#endif