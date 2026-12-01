#ifndef CONSTANTES_TEST_H
#define CONSTANTES_TEST_H

#include <cstddef>
#include <cstdint>

constexpr const char* PUERTO_TEST = "34567";
constexpr std::size_t TAMANIO_LECTURA = 64;
constexpr std::uint8_t OP_CREAR = 0x01;
constexpr std::uint8_t OP_UNIRSE = 0x02;
constexpr std::uint8_t OP_LISTAR = 0x03;
constexpr std::uint8_t OP_LISTAR_MUNDOS = 0x05;
constexpr std::uint8_t OP_INICIAR_MOVIMIENTO = 0x10;
constexpr std::uint8_t OP_DETENER_MOVIMIENTO = 0x11;
constexpr std::uint8_t OP_RESPUESTA_LOBBY = 0x01;
constexpr std::uint8_t OP_JUGADOR_CREADO = 0x02;
constexpr std::uint8_t OP_SNAPSHOT = 0x10;
constexpr std::uint8_t OP_INVALIDO = 0x7F;
constexpr std::uint8_t BYTE_EXITO = 0x01;
constexpr std::uint8_t BYTE_FALLO = 0x00;
constexpr std::uint8_t BYTE_VERDADERO = 0x01;
constexpr std::uint8_t BYTE_FALSO = 0x00;
constexpr std::uint8_t BYTE_ARRIBA = 0x01;
constexpr std::uint8_t BYTE_ABAJO = 0x02;
constexpr std::size_t LARGO_MAXIMO_STRING = 65535;

#endif
