#ifndef CLIENTE_H
#define CLIENTE_H

#include "protocolo_cliente.h"

class Cliente {
private:
    ProtocoloCliente protocolo;
public:
    // Crea el cliente y lo conecta al servidor.
    Cliente(const char* hostname, const char* puerto);

    // Envia una accion de movimiento
    void enviar_accion(const Accion& accion);

    //recibe el estado actual del juego
    JuegoSnapshot recibir_snapshot();
};

#endif
