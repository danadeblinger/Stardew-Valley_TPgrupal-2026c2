#include "receptor.h"

#include <exception>
#include <optional>

Receptor::Receptor(ProtocoloCliente& protocolo, Queue<MensajeServidor>& cola):
    protocolo(protocolo), cola(cola) {}

void Receptor::run() {
    try {
        std::optional<MensajeServidor> mensaje = protocolo.recibir_mensaje();
        while (mensaje && should_keep_running()) {
            cola.push(*mensaje);
            mensaje = protocolo.recibir_mensaje();
        }
    } catch (const std::exception&) {
        // El servidor cerró la conexión, se avisa cerrando la cola
    }
    cola.close();
}
