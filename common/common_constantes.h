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

    CAMA = 0x19,
    COFRE = 0x20,

    DECO_SILLA = 0x21,
    DECO_BARRIL_AGUA = 0x22,
    DECO_BARRIL_ARMAS = 0x23,
    DECO_FLOR_1 = 0x24,
    DECO_FLOR_2 = 0x25,
    DECO_CUADRO_1 = 0x26,
    DECO_CUADRO_2 = 0x27,
    DECO_POZO = 0x28,
    DECO_ESTATUA = 0x29,

    VACA = 0x30,
    GALLINA = 0x31,

    MONEDA_ORO = 0x0F,

    TRAMPA_PINCHES = 0x50,
    TRAMPA_LANZALLAMAS = 0x51,
    COFRE_MAZMORRA = 0x52,
};


enum class TipoEnemigo : std::uint8_t {
    ESQUELETO = 0x01,
    ORCO = 0x02,
    VAMPIRO = 0x03,
    CALAVERA = 0x04,
};

enum class CategoriaObjeto : uint8_t {
    HERRAMIENTA,
    MINERAL,
    PRODUCTO_GRANJA,
    SEMILLA,
    DECORATIVO,
    MUEBLE
};

enum class EstadoObjeto : uint8_t {
    ETAPA_0,
    ETAPA_1,
    ETAPA_2,
    ETAPA_3,
    ETAPA_4,  // Ya listo para los minerales
    ETAPA_5,  // Listo para algunos cultivos
    ETAPA_6
};


enum class AccionAnimada : uint8_t {
    ATACAR,
    DISPARAR,
    PICAR,
    REGAR,
    CAVAR,
    REVIVIR,
    RECIBIR_GOLPE,
    MORIR
};


enum class TipoNotificacion : uint8_t { NECESITA_RIEGO, CULTIVO_LISTO, VACA_LISTA };

enum class TipoLlama : uint8_t { AZUL, VERDE };

constexpr char TECLA_SALIDA_SERVER = 'q';
constexpr int ARGC_SERVIDOR = 2;
constexpr int ARGC_CLIENTE = 1;
constexpr unsigned int MAX_ACCIONES_PENDIENTES = 256;  // limite cola de acciones
constexpr std::uint8_t RESPUESTA_EXITO = 1;
constexpr std::uint8_t RESPUESTA_ERROR = 0;
constexpr unsigned int MAX_MENSAJES_PENDIENTES = 256;
constexpr unsigned int TICKS_POR_SEGUNDO = 30;
constexpr float SEGUNDOS_POR_TICK = 1.0F / TICKS_POR_SEGUNDO;
constexpr unsigned int FRAMES_POR_SEGUNDO = 60;
constexpr float SEGUNDOS_POR_FRAME = 1.0F / FRAMES_POR_SEGUNDO;
constexpr std::uint64_t MAX_ACTUALIZACIONES_POR_TICK = 5;
constexpr float DISTANCIA_MAXIMA_REGALO = 2 * TAMANIO_TILE;
constexpr const char* RUTA_DIRECTORIO_MAPAS = "server/juego_modelo/mapas";
constexpr const char* NOMBRE_MAPA_INICIAL = "caverna";
constexpr float SEGUNDOS_POR_PENALIZACION_SIN_RIEGO = 180.0f;  // 3 minutos
constexpr float VELOCIDAD_VACA = 12;
constexpr float VELOCIDAD_GALLINA = 20;
constexpr uint8_t DIAS_PARA_PRODUCIR_LECHE = 2;
constexpr uint8_t DIAS_PARA_PRODUCIR_HUEVO = 1;

constexpr uint32_t INICIO_ID_NPC = 1000;
constexpr uint32_t INICIO_ID_CULTIVO = 10000;
constexpr uint32_t INICIO_ID_COFRE = 20000;
constexpr uint32_t INICIO_ID_ENEMIGO = 30000;
constexpr uint32_t INICIO_ID_ITEM = 40000;
constexpr uint32_t INICIO_ID_ANIMAL = 60000;

constexpr uint16_t COSTO_ENERGIA_HERRAMIENTA = 2;


constexpr const char* RUTA_CONFIG_TILES = "common/config";

constexpr float SEGUNDOS_POR_MIN = 60;
constexpr float HORAS_POR_DIA = 20;  // de 6 am a 2 am
constexpr float HORA_INICIO_DIA = 6;

constexpr int ESCALA_MUNDO = 2;
constexpr std::uint8_t CASILLERO_INICIAL_ESPADA = 3;
constexpr const char* RUTA_ENEMIGOS = "client/Assets/Caverns/Enemies/";
constexpr float DURACION_FRAME_ANIMACION = 0.1F;  // segundos que dura cada frame de una animacion

// dinero y recompensas
constexpr int ORO_INICIAL_MINIMO = 0;
constexpr int ORO_INICIAL_MAXIMO = 100;
constexpr int ORO_DROP_MINIMO = 5;
constexpr int ORO_DROP_MAXIMO = 20;
constexpr int PROBABILIDAD_ORO_ESQUELETO = 40;
constexpr int PROBABILIDAD_ORO_ORCO = 50;
constexpr int PROBABILIDAD_ORO_VAMPIRO = 70;
constexpr int PROBABILIDAD_PLATA_ORCO = 20;
constexpr float SEGUNDOS_REVIVIR_VAMPIRO = 25;

// sprites
constexpr const char* RUTA_JUGADOR = "client/Assets/Characters/Generic/";
constexpr const char* RUTA_ITEMS = "client/Assets/Caverns/items and trap_animation/";
constexpr const char* RUTA_FUENTE = "client/Assets/Fuentes/fuente.ttf";
constexpr float DURACION_FRAME_ACCION_JUGADOR = 0.04F;  // 10 frames = 0.4 s = cooldown del jugador
constexpr float MITAD_ANCHO_HITBOX_JUGADOR = 6;
constexpr float MITAD_ALTO_HITBOX_JUGADOR = 7;

constexpr const char* CAPA_CUERPO = "base";
constexpr const char* CAPA_HERRAMIENTAS = "tools";
constexpr const char* ESTILO_PELO_JUGADOR = "longhair";

constexpr const char* RUTA_CONFIG_JUEGO = "server/configuracion/configuracion_juego.toml";

constexpr uint16_t MULTIPLICADOR_DANIO_LLAMA_VERDE = 2;
constexpr float DIVISOR_VELOCIDAD_LLAMA_VERDE = 2;

constexpr uint32_t INICIO_ID_TRAMPA = 50000;

#define INVENTARIO_JUGADOR_CAPACIDAD 9
#define INVENTARIO_COFRE_CAPACIDAD 30
#define APILAMIENTO_MAXIMO 50
#define COOLDOWN_JUGADOR 0.4F
#define RANGO_ACCION_JUGADOR 24
#define ANCHO_HITBOX_JUGADOR 12
#define ALTO_HITBOX_JUGADOR 14
#define SEGUNDOS_REVIVIR_ESQUELETO 60
#define TAMANIO_LLAMA 7.0F
#define VIDA_LLAMA_SEGUNDOS 4
#define RADIO_DETECCION_SANGRE 100
#define LADO_HITBOX_ITEM 10
#define ANCHO_BARRA_MAXIMA 150
#define TIEMPO_MIN_HASTA_CAMBIAR_ACCION 2
#define TIEMPO_MAX_HASTA_CAMBIAR_ACCION 5
#define CLIENTE_ARGC 3

// float hora = HORA_INICIO_DIA + (tiempo_dia / SEGUNDOS_POR_DIA) * HORAS_POR_DIA;
#endif
