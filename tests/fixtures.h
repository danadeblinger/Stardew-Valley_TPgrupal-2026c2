#ifndef FIXTURES_H
#define FIXTURES_H

#include <gtest/gtest.h>

#include "client/protocolo_cliente.h"
#include "server/red/protocolo_servidor.h"
#include "tests/constantes_test.h"
#include "tests/extremo_skt.h"

// El cliente y el servidor conectados entre si
class ClienteYServidor: public ::testing::Test {
protected:
    Socket aceptador{PUERTO_TEST};
    ProtocoloCliente cliente{Socket("localhost", PUERTO_TEST)};
    ProtocoloServidor servidor{aceptador.accept()};
};

// el cliente habla con un extremo skt que hace de servidor
class ClienteYSkt: public ::testing::Test {
protected:
    Socket aceptador{PUERTO_TEST};
    ProtocoloCliente cliente{Socket("localhost", PUERTO_TEST)};
    ExtremoSkt skt{aceptador.accept()};
};

// El servidor habla con un extremo skt que hace de cliente
class SktYServidor: public ::testing::Test {
protected:
    Socket aceptador{PUERTO_TEST};
    ExtremoSkt skt{Socket("localhost", PUERTO_TEST)};
    ProtocoloServidor servidor{aceptador.accept()};
};

#endif
