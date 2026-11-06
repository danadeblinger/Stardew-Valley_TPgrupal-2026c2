#ifndef COMMON_DIRECCION_H
#define COMMON_DIRECCION_H

#include <cstdint>

enum class Direccion : std::uint8_t {
    ARRIBA = 0x01,
    ABAJO = 0x02,
    IZQUIERDA = 0x03,
    DERECHA = 0x04
};

#endif
