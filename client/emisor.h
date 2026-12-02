#ifndef EMISOR_H
#define EMISOR_H

#include "common/common_mensajes.h"
#include "common/common_queue.h"
#include "common/common_thread.h"

#include "protocolo_cliente.h"

// Saca las acciones de la cola y las manda al servidor por el socket
class Emisor: public Thread {
private:
    ProtocoloCliente& protocolo;
    Queue<AccionCliente>& cola;
    void run() override;

public:
    Emisor(ProtocoloCliente& protocolo, Queue<AccionCliente>& cola);
};

#endif
