#ifndef ACEPTADOR_H
#define ACEPTADOR_H

#include <list>

#include "common/common_socket.h"
#include "common/common_thread.h"
#include "server/lobby/monitor_lobby.h"

#include "client_handler.h"

class Aceptador: public Thread {
private:
    Socket socket_aceptador;
    MonitorLobby& lobby;
    std::list<ClientHandler> clientes;

    void run() override;
    void juntar_muertos();
    void matar_a_todos();

public:
    Aceptador(Socket&& socket_aceptador, MonitorLobby& lobby);
    void stop() override;
    ~Aceptador() override;
};

#endif
