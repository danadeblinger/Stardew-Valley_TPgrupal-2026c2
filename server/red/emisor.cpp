#include "emisor.h"

#include <exception>
#include <iostream>

Emisor::Emisor(ProtocoloServidor& protocolo, ColaActualizacion& cola):
        protocolo(protocolo), cola(cola) {}

void Emisor::run() {
    try {
        while (should_keep_running()) {
            protocolo.enviar_mensaje(cola.pop());
        }
    } catch (const ClosedQueue&) {
        // Cierre normal al desconectarse el cliente
    } catch (const std::exception& e) {
        std::cerr << "Error Emisor Servidor: " << e.what() << '\n';
    }
    protocolo.apagar();
}
