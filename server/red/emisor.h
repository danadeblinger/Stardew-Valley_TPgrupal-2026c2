#ifndef EMISOR_H
#define EMISOR_H

#include "common/common_thread.h"
#include "server/lobby/cola_actualizacion.h"

#include "protocolo_servidor.h"

class Emisor: public Thread {
private:
    ProtocoloServidor& protocolo;
    ColaActualizacion& cola;
    void run() override;

public:
    Emisor(ProtocoloServidor& protocolo, ColaActualizacion& cola);
};

#endif
