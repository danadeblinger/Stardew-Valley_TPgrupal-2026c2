#ifndef SERVIDOR_H
#define SERVIDOR_H

#include <string>

#include "server/lobby/monitor_lobby.h"
#include "server/red/aceptador.h"
#include "server/red/consola_servidor.h"

class Servidor {
private:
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
