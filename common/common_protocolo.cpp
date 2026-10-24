#include "common_protocolo.h"

#include <iostream>
#include <utility>
#include <vector>

Protocolo::Protocolo(Socket&& socket): socket(std::move(socket)) {}

uint8_t Protocolo::recibir_uint8() {
    uint8_t valor;
    socket.recvall(&valor, sizeof(valor));
    return valor;
}

uint16_t Protocolo::recibir_uint16() {
    uint16_t valor;
    socket.recvall(&valor, sizeof(valor));
    return ntohs(valor);
}

std::string Protocolo::recibir_string(uint16_t long_str) {
    std::vector<char> buf(long_str);
    socket.recvall(buf.data(), long_str);
    return std::string(buf.begin(), buf.end());
}

void Protocolo::enviar_uint8(uint8_t valor) { socket.sendall(&valor, sizeof(valor)); }

void Protocolo::enviar_string(const std::string& str) { socket.sendall(str.c_str(), str.size()); }

void Protocolo::enviar_uint16(uint16_t valor) {
    uint16_t valor_net = htons(valor);
    socket.sendall(&valor_net, sizeof(valor_net));
}

void Protocolo::cerrar() {
    if (cerrado) {
        return;
    }
    cerrado = true;
    try {
        socket.shutdown(SHUT_RDWR);
    } catch (...) {
        std::cerr << "Error al apagar el socket." << std::endl;
    }
    try {
        socket.close();
    } catch (...) {
        std::cerr << "Error al cerrar el socket." << std::endl;
    }
}
