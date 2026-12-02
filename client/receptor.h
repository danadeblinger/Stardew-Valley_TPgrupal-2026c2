#ifndef RECEPTOR_H
#define RECEPTOR_H

#include "common/common_mensajes.h"
#include "common/common_queue.h"
#include "common/common_thread.h"

#include "protocolo_cliente.h"

// Lee del servidor y deja los mensajes en la cola para el hilo principal
class Receptor: public Thread {
private:
    ProtocoloCliente& protocolo;
    Queue<MensajeServidor>& cola;
    void run() override;

public:
    Receptor(ProtocoloCliente& protocolo, Queue<MensajeServidor>& cola);
};

#endif
