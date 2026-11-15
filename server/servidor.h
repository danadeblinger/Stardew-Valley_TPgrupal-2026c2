#ifndef SERVIDOR_H
#define SERVIDOR_H

#include <string>

#include "common/catalogo_tiles.h"
#include "server/juego_modelo/configuracion_juego.h"
#include "server/juego_modelo/gestor_mapas.h"
#include "server/juego_modelo/registro_objetos.h"
#include "server/lobby/monitor_lobby.h"
#include "server/red/aceptador.h"
#include "server/red/consola_servidor.h"

class Servidor {
private:
    CatalogoTiles catalogo_tiles;
    GestorMapas gestor_mapas;
    RegistroObjetos registro_objetos;
    ConfiguracionJuego configuracion;
    MonitorLobby lobby;
    Aceptador aceptador;
    ConsolaServidor consola;

public:
    explicit Servidor(const std::string& puerto);
    Servidor(const Servidor&) = delete;
    Servidor& operator=(const Servidor&) = delete;

    void ejecutar();
};

#endif
