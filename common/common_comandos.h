#ifndef COMMON_COMANDOS_H
#define COMMON_COMANDOS_H

#include <cstdint>

enum TipoComando : std::uint8_t {
    COMENZAR_MOVIMIENTO = 0x01,
    DETENER_MOVIMIENTO = 0x02,
    CHAT_PUBLICO = 0x03,
    CHAT_PRIVADO = 0x04,
    OFRECER_REGALO = 0x05,
    RESPONDER_REGALO = 0x06,

};

enum class Direccion : std::uint8_t {
    ARRIBA = 0x01,
    ABAJO = 0x02,
    IZQUIERDA = 0x03,
    DERECHA = 0x04
};

#endif
