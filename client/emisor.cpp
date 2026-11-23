#include "emisor.h"

#include <exception>

Emisor::Emisor(ProtocoloCliente& protocolo, Queue<AccionCliente>& cola):
    protocolo(protocolo), cola(cola) {}

void Emisor::run() {
    try {
        while (should_keep_running()) {
            const AccionCliente accion = cola.pop();
            protocolo.enviar_accion(accion);
        }
    } catch (const std::exception&) {
        // La cola se cerro o el socket se apago
    }
}
