#include "emisor.h"

#include <stdexcept>

Emisor::Emisor(ProtocoloServidor& protocolo, ColaActualizacion& cola):
    protocolo(protocolo), cola(cola) {}

void Emisor::run() {
    try {
        while (should_keep_running()) {
            const JuegoSnapshot snapshot = cola.pop();
            protocolo.enviar_snapshot(snapshot);
        }
    } catch (const ClosedQueue&) {
        // el ClientHandler cerro la cola
    } catch (const std::runtime_error&) {
        // se corto la conexion mientras se enviaba
    }
}