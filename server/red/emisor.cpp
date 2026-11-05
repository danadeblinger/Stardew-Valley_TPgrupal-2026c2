#include "emisor.h"

#include <stdexcept>

Emisor::Emisor(ProtocoloServidor& protocolo, ColaActualizacion& cola):
    protocolo(protocolo), cola(cola) {}

void Emisor::run() {
    try {
        while (should_keep_running()) {
            protocolo.enviar_mensaje(cola.pop());
        }
    } catch (const std::exception&) {

    }
    protocolo.apagar();
}
