#include "aceptador.h"

#include <utility>

#include <sys/socket.h>

#include "common/common_liberror.h"

Aceptador::Aceptador(Socket&& socket_aceptador, MonitorLobby& lobby):
        socket_aceptador(std::move(socket_aceptador)), lobby(lobby) {}

Aceptador::~Aceptador() { matar_a_todos(); }

void Aceptador::run() {
    while (should_keep_running()) {
        try {
            Socket peer = socket_aceptador.accept();
            juntar_muertos();
            clientes.emplace_back(std::move(peer), lobby);
            clientes.back().start();
        } catch (const LibError&) {
            if (should_keep_running()) {
                throw;
            }
        }
    }
    matar_a_todos();
}

void Aceptador::juntar_muertos() {
    for (auto it = clientes.begin(); it != clientes.end();) {
        if (it->is_alive()) {
            ++it;
            continue;
        }
        it->join();
        it = clientes.erase(it);
    }
}

void Aceptador::matar_a_todos() {
    for (ClientHandler& cliente: clientes) {
        cliente.matar();
        cliente.join();
    }
    clientes.clear();
}

void Aceptador::stop() {
    Thread::stop();
    socket_aceptador.shutdown(SHUT_RDWR);
}
