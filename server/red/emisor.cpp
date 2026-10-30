#include "emisor.h"

#include <stdexcept>

Emisor::Emisor(ProtocoloServidor& protocolo, ColaActualizacion& cola):
    protocolo(protocolo), cola(cola) {}

void Emisor::run() {
    try {
        while (should_keep_running()) {
            const MensajeServidor mensaje = cola.pop();
            protocolo.enviar_mensaje(mensaje);
        }
    } catch (const ClosedQueue&) {
        // el ClientHandler cerro la cola
    } catch (const std::runtime_error&) {
        // se corto la conexion mientras se enviaba
    }
}