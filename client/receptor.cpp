#include "receptor.h"

#include <exception>
#include <iostream>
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
    } catch (const ClosedQueue&) {
        // La cola cerró normal
    } catch (const std::exception& e) {
        std::cerr << "Error Receptor Cliente: " << e.what() << '\n';
    }
    cola.close();
}
