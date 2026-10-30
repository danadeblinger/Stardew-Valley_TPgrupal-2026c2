#ifndef SERVIDOR_H
#define SERVIDOR_H

#include <string>

#include "server/lobby/monitor_lobby.h"
#include "juego_modelo/gestor_mapas.h"
#include "server/red/aceptador.h"
#include "server/red/consola_servidor.h"

class Servidor {
private:
    GestorMapas gestor_mapas;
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
