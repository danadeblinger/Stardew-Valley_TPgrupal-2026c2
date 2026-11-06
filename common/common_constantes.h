#ifndef COMMON_CONSTANTES_H
#define COMMON_CONSTANTES_H

#include <cstdint>

#define TAMANIO_TILE 16

enum class Calidad : uint8_t { BASE, BUENO, EXCELENTE, INCREIBLE, PERFECTA };

enum class TipoObjeto : std::uint8_t {
    NINGUNO = 0x00,

    PICO = 0x01,
    REGADERA = 0x02,
    PALA = 0x03,
    ESPADA = 0x04,

    CARBON = 0x05,
    LAPISLAZULI = 0x06,
    PLATA = 0x07,
    ORO = 0x08,

    FRUTILLA = 0x09,
    CEBOLLA_VERDEO = 0x0A,
    PAPA = 0x0B,
    CALABAZA = 0x0C,
    LECHE = 0x0D,
    HUEVO = 0x0E,

    SEMILLA_FRUTILLA = 0x10,
    SEMILLA_CEBOLLA_VERDEO = 0x11,
    SEMILLA_PAPA = 0x12,
    SEMILLA_CALABAZA = 0x13,

    CAMA = 0x1F,
    COFRE = 0x20,

    DECO_SILLA = 0x21,
    DECO_BARRIL_AGUA = 0x22,
    DECO_BARRIL_ARMAS = 0x23,
    DECO_FLOR_1 = 0x24,
    DECO_FLOR_2 = 0x25,
    DECO_CUADRO_1 = 0x26,
    DECO_CUADRO_2 = 0x27,
    DECO_POZO = 0x28,
    DECO_ESTATUA = 0x29
};

enum Enemigo : std::uint8_t {
    ESQUELETO = 0x01,
    ORCO = 0x02,
    VAMPIRO = 0x03,
    VAMPIRA = 0x04,
    CALAVERA = 0x05,
    TRAMPA_PINCHES = 0x06,
    TRAMPA_LANZALLAMAS = 0x07
};

enum class TipoTerreno : uint8_t {
    PASTO_1 = 0,
    PASTO_2 = 1,
    PISO_ADOQUIN = 2,
    AGUA = 3,
    TIERRA_1 = 4,
    TIERRA_2 = 5,
    PISO_CAVERNA = 6,
    PISO_MADERA = 7,
    PARED_CABANIA = 8,
    PARED_CAVERNA = 9
};

enum class CategoriaObjeto : uint8_t {
    HERRAMIENTA,
    MINERAL,
    PRODUCTO_GRANJA,
    SEMILLA,
    DECORATIVO,
    MUEBLE
};


enum class TipoObstaculo : std::uint8_t { ROCA = 0, ARBOL = 1, CABANIA = 2 };

constexpr char TECLA_SALIDA_SERVER = 'q';
constexpr int ARGC_SERVIDOR = 2;
constexpr int ARGC_CLIENTE = 1;
constexpr unsigned int MAX_ACCIONES_PENDIENTES = 256; // limite cola de acciones
constexpr std::uint8_t RESPUESTA_EXITO = 1;
constexpr std::uint8_t RESPUESTA_ERROR = 0;
constexpr unsigned int MAX_SNAPSHOTS_PENDIENTES = 8;
constexpr unsigned int TICKS_POR_SEGUNDO = 30;
constexpr float SEGUNDOS_POR_TICK = 1.0F / TICKS_POR_SEGUNDO;
constexpr unsigned int FRAMES_POR_SEGUNDO = 60;
constexpr float SEGUNDOS_POR_FRAME = 1.0F / FRAMES_POR_SEGUNDO;
constexpr std::uint64_t MAX_ACTUALIZACIONES_POR_TICK = 5;
constexpr float DISTANCIA_MAXIMA_REGALO = 2 * TAMANIO_TILE;
constexpr const char* RUTA_DIRECTORIO_MAPAS = "server/juego_modelo/mapas";
constexpr const char* NOMBRE_MAPA_INICIAL = "pueblo";


#endif
