#ifndef CLIENTE_H
#define CLIENTE_H

#include "common/common_protocolo.h"

class Cliente {
private:
    Protocolo protocolo;

public:
    // Crea el cliente y lo conecta al servidor.
    Cliente(const char* hostname, const char* puerto);
};

#endif
