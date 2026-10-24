#ifndef COMMON_COMANDOS_H
#define COMMON_COMANDOS_H

#include <cstdint>

enum TipoComando : std::uint8_t {
    COMENZAR_MOVIMIENTO = 0x01,
    DETENER_MOVIMIENTO = 0x02,

};

enum Direccion : std::uint8_t {
    ARRIBA = 0x01,
    ABAJO = 0x02,
    IZQUIERDA = 0x03,
    DERECHA = 0x04,
    ARRIBA_IZQUIERDA = 0x05,
    ARRIBA_DERECHA = 0x06,
    ABAJO_IZQUIERDA = 0x07,
    ABAJO_DERECHA = 0x08
};

#endif
