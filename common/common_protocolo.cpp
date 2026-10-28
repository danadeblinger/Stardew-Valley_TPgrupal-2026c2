#include "common_protocolo.h"

#include <iostream>
#include <utility>
#include <vector>
#include <limits>
#include <stdexcept>

#include <arpa/inet.h>
#include <sys/socket.h>

#include "common_liberror.h"

Protocolo::Protocolo(Socket&& socket): socket(std::move(socket)) {}

void Protocolo::enviar_o_lanzar(const void* datos, unsigned int tam) {
    if (socket.sendall(datos, tam) != static_cast<int>(tam)) {
        throw std::runtime_error("Conexion cerrada durante el envio");
    }
}

void Protocolo::recibir_o_lanzar(void* datos, unsigned int tam) {
    if (socket.recvall(datos, tam) != static_cast<int>(tam)) {
        throw std::runtime_error("Conexion cerrada durante la recepcion");
    }
}

std::optional<std::uint8_t> Protocolo::intentar_recibir_uint8() {
    std::uint8_t valor = 0;
    if (socket.recvall(&valor, sizeof(valor)) == 0) {
        return std::nullopt;
    }
    return valor;
}

std::uint8_t Protocolo::recibir_uint8() {
    std::uint8_t valor = 0;
    recibir_o_lanzar(&valor, sizeof(valor));
    return valor;
}

std::uint16_t Protocolo::recibir_uint16() {
    std::uint16_t valor_red = 0;
    recibir_o_lanzar(&valor_red, sizeof(valor_red));
    return ntohs(valor_red);
}

<<<<<<< HEAD
void Protocolo::enviar_uint8(uint8_t valor) { socket.sendall(&valor, sizeof(valor)); }

void Protocolo::enviar_string(const std::string& str) { socket.sendall(str.c_str(), str.size()); }
=======
std::string Protocolo::recibir_string() {
    const std::uint16_t largo = recibir_uint16();
    std::string valor(largo, '\0');
    recibir_o_lanzar(valor.data(), largo);
    return valor;
}

void Protocolo::enviar_uint8(std::uint8_t valor) { enviar_o_lanzar(&valor, sizeof(valor)); }

void Protocolo::enviar_uint16(std::uint16_t valor) {
    const std::uint16_t valor_red = htons(valor);
    enviar_o_lanzar(&valor_red, sizeof(valor_red));
}
>>>>>>> origin/red-servidor

void Protocolo::enviar_uint32(std::uint32_t valor) {
    const std::uint32_t valor_red = htonl(valor);
    enviar_o_lanzar(&valor_red, sizeof(valor_red));
}

void Protocolo::enviar_string(const std::string& valor) {
    if (valor.size() > std::numeric_limits<std::uint16_t>::max()) {
        throw std::length_error("El string no entra en un campo de 2 bytes");
    }
    enviar_uint16(static_cast<std::uint16_t>(valor.size()));
    enviar_o_lanzar(valor.data(), static_cast<unsigned int>(valor.size()));
}

void Protocolo::apagar() {
    try {
        socket.shutdown(SHUT_RDWR);
    } catch (const LibError&) {
        // Si el socket ya estaba apagado
    }
<<<<<<< HEAD
    try {
        socket.close();
    } catch (...) {
        std::cerr << "Error al cerrar el socket." << std::endl;
    }
=======
>>>>>>> origin/red-servidor
}
