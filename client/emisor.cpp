#include "emisor.h"

#include <exception>
#include <iostream>

Emisor::Emisor(ProtocoloCliente& protocolo, Queue<AccionCliente>& cola):
        protocolo(protocolo), cola(cola) {}

void Emisor::run() {
    try {
        while (should_keep_running()) {
            const AccionCliente accion = cola.pop();
            protocolo.enviar_accion(accion);
        }
    } catch (const ClosedQueue&) {
        // La cola se cerro normal al termianr la partida
    } catch (const std::exception& e) {
        std::cerr << "Error Emisor Cliente: " << e.what() << '\n';
    }
}
