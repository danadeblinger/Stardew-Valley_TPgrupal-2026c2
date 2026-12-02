#include "common_protocolo.h"

#include <cerrno>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

#include <arpa/inet.h>
#include <sys/socket.h>

#include "common_constantes.h"
#include "common_liberror.h"

Protocolo::Protocolo(Socket&& socket): socket(std::move(socket)) {}

void Protocolo::enviar_o_lanzar(const void* datos, unsigned int tam) {
    if (socket.sendall(datos, tam) != static_cast<int>(tam)) {
        throw LibError(EPIPE, "Conexion cerrada durante el envio: ");
    }
}

void Protocolo::recibir_o_lanzar(void* datos, unsigned int tam) {
    if (socket.recvall(datos, tam) != static_cast<int>(tam)) {
        throw LibError(EPIPE, "Conexion cerrada durante la recepcion: ");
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

std::uint32_t Protocolo::recibir_uint32() {
    std::uint32_t valor_red = 0;
    recibir_o_lanzar(&valor_red, sizeof(valor_red));
    return ntohl(valor_red);
}

float Protocolo::recibir_coordenada() {
    const std::int32_t entero = static_cast<std::int32_t>(recibir_uint32());
    return static_cast<float>(entero) / FACTOR_COORDENADA_RED;
}

std::string Protocolo::recibir_string() {
    const std::uint16_t largo = recibir_uint16();
    std::string valor(largo, '\0');
    recibir_o_lanzar(valor.data(), largo);
    return valor;
}

bool Protocolo::recibir_bool() {
    std::uint8_t byte_recibido = this->recibir_uint8();
    return (byte_recibido != 0);
}

std::optional<OpcodeCS> Protocolo::intentar_recibir_opcode_cs() {
    const std::optional<std::uint8_t> valor = intentar_recibir_uint8();
    if (!valor) {
        return std::nullopt;
    }
    return static_cast<OpcodeCS>(*valor);
}

std::optional<OpcodeSC> Protocolo::intentar_recibir_opcode_sc() {
    const std::optional<std::uint8_t> valor = intentar_recibir_uint8();
    if (!valor) {
        return std::nullopt;
    }
    return static_cast<OpcodeSC>(*valor);
}


void Protocolo::enviar_opcode_cs(OpcodeCS opcode) {
    enviar_uint8(static_cast<std::uint8_t>(opcode));
}

void Protocolo::enviar_opcode_sc(OpcodeSC opcode) {
    enviar_uint8(static_cast<std::uint8_t>(opcode));
}

void Protocolo::enviar_uint8(std::uint8_t valor) { enviar_o_lanzar(&valor, sizeof(valor)); }

void Protocolo::enviar_uint16(std::uint16_t valor) {
    const std::uint16_t valor_red = htons(valor);
    enviar_o_lanzar(&valor_red, sizeof(valor_red));
}

void Protocolo::enviar_uint32(std::uint32_t valor) {
    const std::uint32_t valor_red = htonl(valor);
    enviar_o_lanzar(&valor_red, sizeof(valor_red));
}

void Protocolo::enviar_coordenada(float valor) {
    const std::int32_t entero =
            static_cast<std::int32_t>(std::lround(valor * FACTOR_COORDENADA_RED));
    enviar_uint32(static_cast<std::uint32_t>(entero));
}

void Protocolo::enviar_string(const std::string& valor) {
    if (valor.size() > std::numeric_limits<std::uint16_t>::max()) {
        throw std::length_error("El string no entra en un campo de 2 bytes");
    }
    enviar_uint16(static_cast<std::uint16_t>(valor.size()));
    enviar_o_lanzar(valor.data(), static_cast<unsigned int>(valor.size()));
}

void Protocolo::enviar_bool(bool valor) {
    std::uint8_t byte_a_enviar = valor ? 1 : 0;
    this->enviar_uint8(byte_a_enviar);
}

void Protocolo::apagar() {
    try {
        socket.shutdown(SHUT_RDWR);
    } catch (const LibError&) {
        // Si el socket ya estaba apagado
    }
}
