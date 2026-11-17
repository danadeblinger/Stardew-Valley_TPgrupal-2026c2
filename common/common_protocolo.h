#ifndef COMMON_PROTOCOLO_H
#define COMMON_PROTOCOLO_H

#include <cstdint>
#include <optional>
#include <string>

#include "common_opcodes_protocolo.h"
#include "common_socket.h"
class Protocolo {
private:
    Socket socket;

    void enviar_o_lanzar(const void* datos, unsigned int tam);
    void recibir_o_lanzar(void* datos, unsigned int tam);

protected:
    explicit Protocolo(Socket&& socket);

    // Devuelve nullopt si el otro extremo cierra la conexion
    std::optional<std::uint8_t> intentar_recibir_uint8();

    std::uint8_t recibir_uint8();
    std::uint16_t recibir_uint16();
    std::uint32_t recibir_uint32();
    float recibir_coordenada();
    std::string recibir_string();
    bool recibir_bool();
    std::optional<OpcodeCS> intentar_recibir_opcode_cs();
    std::optional<OpcodeSC> intentar_recibir_opcode_sc();

    void enviar_opcode_cs(OpcodeCS opcode);
    void enviar_opcode_sc(OpcodeSC opcode);
    void enviar_uint8(std::uint8_t valor);
    void enviar_uint16(std::uint16_t valor);
    void enviar_uint32(std::uint32_t valor);
    void enviar_coordenada(float valor);
    void enviar_string(const std::string& valor);
    void enviar_bool(bool valor);

public:
    // Impide copiar el protocolo
    Protocolo(const Protocolo&) = delete;
    Protocolo& operator=(const Protocolo&) = delete;

    // Permite mover el protocolo.
    Protocolo(Protocolo&&) = default;
    Protocolo& operator=(Protocolo&&) = default;

    void apagar();
};

#endif
