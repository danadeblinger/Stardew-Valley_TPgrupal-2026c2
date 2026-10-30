#ifndef COMMON_CONSTANTES_H
#define COMMON_CONSTANTES_H

#include <cstdint>

enum Herramienta : std::uint8_t {
    PICO = 0x01,
    REGADERA = 0x02,
    PALA = 0x03,
    ESPADA = 0x04
};

enum Objeto : std::uint8_t {
    CARBON = 0x01,
    LAPISLAZULI = 0x02,
    PLATA = 0x03,
    ORO = 0x04,

    FRUTILLA = 0x05,
    CEBOLLA_VERDEO = 0x06,
    PAPA = 0x07,
    CALABAZA = 0x08,

    LECHE = 0x09,
    HUEVO = 0x0A
};

enum Enemigo : std::uint8_t {
    ESQUELETO = 0x01,
    ORCO = 0x02,
    VAMPIRO = 0x03,
    CALAVERA = 0x04,
    TRAMPA = 0x05
};

constexpr char TECLA_SALIDA_SERVER = 'q';
constexpr int ARGC_SERVIDOR = 2;
constexpr unsigned int MAX_ACCIONES_PENDIENTES = 256; // limite cola de acciones
constexpr std::uint8_t RESPUESTA_EXITO = 1;
constexpr std::uint8_t RESPUESTA_ERROR = 0;
constexpr unsigned int MAX_SNAPSHOTS_PENDIENTES = 8;
constexpr unsigned int TICKS_POR_SEGUNDO = 30;
constexpr float SEGUNDOS_POR_TICK = 1.0F / TICKS_POR_SEGUNDO;
constexpr std::uint64_t MAX_ACTUALIZACIONES_POR_TICK = 5;
constexpr const char* RUTA_MAPA_POR_DEFECTO = "server/mapas/mapa_prueba.toml";

// ESTO ES SOLO PARA LAS PRUEBAS PERO SE DEFINE EN EL MAPA
constexpr float POSICION_INICIAL_X = 640.0F;
constexpr float POSICION_INICIAL_Y = 640.0F;

#endif
