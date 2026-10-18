#ifndef COMMON_PROTOCOL_H
#define COMMON_PROTOCOL_H

#include <cstdint>
#include <string>

#include <netinet/in.h>

#include "common_socket.h"

class Protocolo {
private:
    Socket socket;
    bool cerrado = false;

public:
    //Recibe el socket que se usara para la comunicacion.
    explicit Protocolo(Socket&& socket);

    // Impide copiar el protocolo.
    Protocolo(const Protocolo&) = delete;
    Protocolo& operator=(const Protocolo&) = delete;

    // Permite mover el protocolo.
    Protocolo(Protocolo&&) = default;
    Protocolo& operator=(Protocolo&&) = default;

    uint8_t recibir_uint8();
    uint16_t recibir_uint16();
    std::string recibir_string( uint16_t long_str);
    void enviar_uint8(uint8_t valor);
    void enviar_uint16(uint16_t valor);
    void enviar_string(const std::string& str);

    void cerrar();
};

#endif