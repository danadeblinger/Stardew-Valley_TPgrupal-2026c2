#ifndef COMMON_CONSTANTES_H
#define COMMON_CONSTANTES_H

#include <cstdint>

// Enums 

enum class Calidad : std::uint8_t { BASE, BUENO, EXCELENTE, INCREIBLE, PERFECTA };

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

    MONEDA_ORO = 0x0F,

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

    TRAMPA_PINCHES = 0x50,
    TRAMPA_LANZALLAMAS = 0x51,
    COFRE_MAZMORRA = 0x52,

    NPC_MARNIE = 0x60,
    NPC_CLINT = 0x61,
    NPC_PIERRE = 0x62,
    NPC_ROBIN = 0x63,
};


enum class TipoEnemigo : std::uint8_t {
    ESQUELETO = 0x01,
    ORCO = 0x02,
    VAMPIRO = 0x03,
    CALAVERA = 0x04,
};

enum class CategoriaObjeto : std::uint8_t {
    HERRAMIENTA,
    MINERAL,
    PRODUCTO_GRANJA,
    SEMILLA,
    DECORATIVO,
    MUEBLE,
    ANIMAL
};

enum class EstadoObjeto : std::uint8_t {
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

// Programa y red
constexpr char TECLA_SALIDA_SERVER = 'q';
constexpr int ARGC_SERVIDOR = 2;
constexpr int CLIENTE_ARGC = 3;
constexpr std::uint8_t RESPUESTA_EXITO = 1;
constexpr std::uint8_t RESPUESTA_ERROR = 0;
constexpr unsigned int MAX_ACCIONES_PENDIENTES = 256; // limite cola de acciones
constexpr unsigned int MAX_MENSAJES_PENDIENTES = 256;
constexpr float FACTOR_COORDENADA_RED = 100.0F;

// Rutas
constexpr const char* RUTA_DIRECTORIO_MAPAS = "server/juego_modelo/mapas";
constexpr const char* NOMBRE_MAPA_INICIAL = "caverna";
constexpr const char* RUTA_CONFIG_TILES = "common/config";
constexpr const char* RUTA_CONFIG_JUEGO = "server/configuracion/configuracion_juego.toml";
constexpr const char* RUTA_ENEMIGOS = "client/Assets/Caverns/Enemies/";
constexpr const char* RUTA_JUGADOR = "client/Assets/Characters/Generic/";
constexpr const char* RUTA_ITEMS = "client/Assets/Caverns/items and trap_animation/";
constexpr const char* RUTA_FUENTE = "client/Assets/Fuentes/Iceberg-Regular.ttf";
constexpr const char* RUTA_MINERALES = "client/Assets/Caverns/Mining/ore.png";
constexpr const char* RUTA_NPCS = "client/Assets/Market/NPCs/";

// Mundo
constexpr int TAMANIO_TILE = 16;
constexpr int ESCALA_MUNDO = 2;
constexpr std::uint8_t CASILLERO_INICIAL_ESPADA = 3;
constexpr std::uint32_t INICIO_ID_TRAMPA = 50000;
constexpr std::uint32_t INICIO_ID_NPC = 1000;
constexpr std::uint32_t INICIO_ID_CULTIVO = 10000;
constexpr std::uint32_t INICIO_ID_COFRE = 20000;
constexpr std::uint32_t INICIO_ID_ENEMIGO = 30000;
constexpr std::uint32_t INICIO_ID_ITEM = 40000;
constexpr std::uint32_t INICIO_ID_ANIMAL = 60000;
constexpr float NPC_ANCHO_HITBOX = 12.0F;
constexpr float NPC_ALTO_HITBOX = 8.0F;

// Tiempo
constexpr unsigned int TICKS_POR_SEGUNDO = 30;
constexpr float SEGUNDOS_POR_TICK = 1.0F / TICKS_POR_SEGUNDO;
constexpr unsigned int FRAMES_POR_SEGUNDO = 60;
constexpr float SEGUNDOS_POR_FRAME = 1.0F / FRAMES_POR_SEGUNDO;
constexpr std::uint64_t MAX_ACTUALIZACIONES_POR_TICK = 5;
constexpr float DISTANCIA_MAXIMA_REGALO = 2 * TAMANIO_TILE;
constexpr float SEGUNDOS_POR_PENALIZACION_SIN_RIEGO = 180.0f;  // 3 minutos
constexpr float SEGUNDOS_POR_MIN = 60;
constexpr float HORAS_POR_DIA = 20;  // de 6 am a 2 am
constexpr float HORA_INICIO_DIA = 6;
constexpr float MINUTOS_POR_HORA = 60;
constexpr int PASO_MINUTOS_RELOJ = 10;
constexpr int HORAS_EN_UN_DIA = 24;
constexpr int HORAS_MEDIO_DIA = 12;
constexpr int UMBRAL_DOS_DIGITOS = 10;

// Reloj
constexpr int RELOJ_MARGEN = 10;
constexpr int RELOJ_RELLENO = 6;
constexpr int RELOJ_TAMANIO_FUENTE = 22;
constexpr std::uint8_t ALPHA_OPACO = 255;
constexpr std::uint8_t ALPHA_FONDO_RELOJ = 150;
#define COLOR_BLANCO 255, 255, 255
#define COLOR_NEGRO 0, 0, 0

// Jugador
constexpr std::uint8_t INVENTARIO_JUGADOR_CAPACIDAD = 9;
constexpr std::uint8_t INVENTARIO_COFRE_CAPACIDAD = 30;
constexpr std::uint8_t APILAMIENTO_MAXIMO = 50;
constexpr float COOLDOWN_JUGADOR = 0.4F;
constexpr float RANGO_ACCION_JUGADOR = 24.0F;
constexpr float ANCHO_HITBOX_JUGADOR = 12.0F;
constexpr float ALTO_HITBOX_JUGADOR = 14.0F;
constexpr float MITAD_ANCHO_HITBOX_JUGADOR = 6;
constexpr float MITAD_ALTO_HITBOX_JUGADOR = 7;
constexpr std::uint16_t COSTO_ENERGIA_HERRAMIENTA = 2;
constexpr uint16_t COSTO_ENERGIA_POR_ACCION= 2;
constexpr int ORO_INICIAL_MINIMO = 0;
constexpr int ORO_INICIAL_MAXIMO = 100;

// Cultivos y animales
constexpr float VELOCIDAD_VACA = 12;
constexpr float VELOCIDAD_GALLINA = 20;
constexpr std::uint8_t DIAS_PARA_PRODUCIR_LECHE = 2;
constexpr std::uint8_t DIAS_PARA_PRODUCIR_HUEVO = 1;
constexpr int TIEMPO_MIN_HASTA_CAMBIAR_ACCION = 2;
constexpr int TIEMPO_MAX_HASTA_CAMBIAR_ACCION = 5;

// Enemigos y drops
constexpr int ORO_DROP_MINIMO = 5;
constexpr int ORO_DROP_MAXIMO = 20;
constexpr int PROBABILIDAD_ORO_ESQUELETO = 40;
constexpr int PROBABILIDAD_ORO_ORCO = 50;
constexpr int PROBABILIDAD_ORO_VAMPIRO = 70;
constexpr int PROBABILIDAD_PLATA_ORCO = 20;

constexpr float SEGUNDOS_REVIVIR_ESQUELETO = 60;
constexpr float SEGUNDOS_REVIVIR_VAMPIRO = 25;
constexpr float RADIO_DETECCION_SANGRE = 100;
constexpr std::uint16_t MULTIPLICADOR_DANIO_LLAMA_VERDE = 2;
constexpr float DIVISOR_VELOCIDAD_LLAMA_VERDE = 2;
constexpr float TAMANIO_LLAMA = 7.0F;
constexpr float VIDA_LLAMA_SEGUNDOS = 4.0F;

constexpr float LADO_HITBOX_ITEM = 10.0F;
constexpr float ANCHO_HITBOX_ESQUELETO = 12.0F;
constexpr float ALTO_HITBOX_ESQUELETO = 18.0F;
constexpr float ANCHO_HITBOX_ORCO = 16.0F;
constexpr float ALTO_HITBOX_ORCO = 20.0F;
constexpr float ANCHO_HITBOX_VAMPIRO = 14.0F;
constexpr float ALTO_HITBOX_VAMPIRO = 20.0F;
constexpr float ANCHO_HITBOX_CALAVERA = 14.0F;
constexpr float ALTO_HITBOX_CALAVERA = 14.0F;
constexpr float VELOCIDAD_CALAVERA = 0.0F;  // no camina
constexpr float RANGO_ACCION_CALAVERA = 2.0F;
constexpr std::uint16_t DANIO_CONTACTO_CALAVERA = 0;  // solo daña con las llamas
constexpr float MITAD_ANCHO_SPRITE_ENEMIGO = 8; // Desplazamiento del enemigo respecto de su posición
constexpr float MITAD_ALTO_SPRITE_ENEMIGO = 10;


// Cliente / sprites
constexpr float DURACION_FRAME_ANIMACION = 0.1F;
constexpr float DURACION_FRAME_ACCION_JUGADOR = 0.04F;  // 10 frames = 0.4 s = cooldown
constexpr const char* CAPA_CUERPO = "base";
constexpr const char* CAPA_HERRAMIENTAS = "tools";
constexpr const char* ESTILO_PELO_JUGADOR = "longhair";
constexpr int ANCHO_BARRA_MAXIMA = 150;

// Chat
constexpr char PREFIJO_COMANDO_CHAT = '/';
constexpr char PREFIJO_CHAT_PRIVADO = '@';
constexpr const char* MSG_USO_CHAT_PRIVADO = "Uso: @usuario mensaje";
constexpr const char* CMD_CONSULTAR_CATALOGO = "consultar_catalogo";
constexpr const char* CMD_COMPRAR = "comprar";
constexpr const char* CMD_VENDER = "vender";
constexpr const char* MSG_USO_COMPRAR = "Uso: /comprar <item> <cantidad>  (por ej /comprar vacas 2)";
constexpr const char* MSG_USO_VENDER = "Uso: /vender <item> <cantidad>  (por ej /vender orbe_oro 5)";
constexpr const char* MSG_COMANDO_DESCONOCIDO = "Comando desconocido. Probá con /consultar_catalogo, /comprar o /vender";
constexpr std::uint8_t CANTIDAD_POR_DEFECTO = 1;
constexpr const char* PREFIJO_ORBE = "orbe_";

#endif
