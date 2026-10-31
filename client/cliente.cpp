#include "cliente.h"

Cliente::Cliente(const char* hostname, const char* puerto)
    : protocolo(Socket(hostname, puerto)) {}


void Cliente::enviar_accion(const Accion& accion) {
    protocolo.enviar_accion(accion);
}

JuegoSnapshot Cliente::recibir_snapshot() {
    return protocolo.recibir_snapshot();
}    