#ifndef COMMON_CONSTANTES_H
#define COMMON_CONSTANTES_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>

#include <SDL2/SDL.h>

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

    DECO_BARRIL_ARMAS = 33,
    DECO_FLOR_1 = 34,
    DECO_FLOR_2 = 35,
    DECO_CUADRO_1 = 36,
    DECO_CUADRO_2 = 37,
    DECO_PINO = 38,
    DECO_ESTATUA_ESQUELETO = 39,
    DECO_CUADRO_3 = 40,
    DECO_ESTATUA_GATO = 41,
    DECO_CUADRO_CALAMAR = 42,
    DECO_ESTATUA = 43,

    VACA = 0x30,
    GALLINA = 0x31,

    TRAMPA_PINCHES = 0x50,
    TRAMPA_LANZALLAMAS = 0x51,
    COFRE_MAZMORRA = 0x52,

    NPC_MARNIE = 0x60,
    NPC_CLINT = 0x61,
    NPC_PIERRE = 0x62,
    NPC_ROBIN = 0x63,

    ROCA_CARBON = 0x70,
    ROCA_LAPISLAZULI = 0x71,
    ROCA_PLATA = 0x72,
    ROCA_ORO = 0x73,

    MUEBLE_SET = 0x80,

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
    ETAPA_4,
    ETAPA_5,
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
    MORIR,
    ORDENAR,      // la vaca entrega la leche
    PONER_HUEVO   // la gallina pone un huevo
    };

enum class TipoNotificacion : uint8_t { NECESITA_RIEGO, CULTIVO_LISTO, VACA_LISTA };

enum class TipoLlama : uint8_t { AZUL, VERDE };

enum class IdSet : uint8_t { CULTIVOS, METALES, ANIMALES, PELEA, DINERO };

enum class AccionCheat : uint8_t { AGREGAR, QUITAR, COMPLETAR, CUIDAR };

enum class ObjetivoCheat : uint8_t {
    ORO,
    VIDA,
    ENERGIA,
    SET_PELEA,
    SET_MINERALES,
    SET_CULTIVOS,
    SET_ANIMALES,
    SET_DINERO,
    TODOS_LOS_SETS,
    NIVEL_MAZMORRA,
    GRANJA_CULTIVOS,
    GRANJA_ANIMALES,
    DIA
};

#include "color_ropa.h"

enum class EstiloPelo : uint8_t {
    BOWL = 0x00,
    CURLY = 0x01,
    LONG = 0x02,
    MOP = 0x03,
    SHORT = 0x04,
    SPIKEY = 0x05
};

// personalizacion
constexpr const char* PELO_BOWLHAIR = "bowlhair";
constexpr const char* PELO_CURLYHAIR = "curlyhair";
constexpr const char* PELO_LONGHAIR = "longhair";
constexpr const char* PELO_MOPHAIR = "mophair";
constexpr const char* PELO_SHORTHAIR = "shorthair";
constexpr const char* PELO_SPIKEYHAIR = "spikeyhair";
constexpr uint8_t CANTIDAD_ESTILOS_PELO = 6;

// Ventana
constexpr const char* NOMBRE_VENTANA = "Stardew Valley";
constexpr int ANCHO_VENTANA = 800;
constexpr int ALTO_VENTANA = 600;

// Transparecia y colores (R, G, B)
constexpr std::uint8_t ALPHA_FONDO_CHAT = 185;
constexpr std::uint8_t ALPHA_PANTALLA_FIN_DIA = 170;
constexpr SDL_Color COLOR_DORADO{255, 215, 0, 255};
constexpr SDL_Color COLOR_CHAT_PRIVADO{255, 150, 255, 255};
constexpr SDL_Color COLOR_CHAT_NPC{255, 220, 100, 255};
constexpr SDL_Color COLOR_CHAT_ERROR{255, 90, 90, 255};
constexpr SDL_Color COLOR_CHAT_SISTEMA{130, 200, 255, 255};
constexpr SDL_Color COLOR_MADERA_OSCURA{105, 65, 35, 255};
constexpr SDL_Color COLOR_MADERA_CLARA{225, 185, 125, 255};
constexpr SDL_Color COLOR_CASILLERO{205, 157, 100, 255};
constexpr SDL_Color COLOR_CASILLERO_SELECCIONADO{255, 220, 0, 255};
constexpr SDL_Color COLOR_BARRA_VIDA{200, 30, 30, 255};
constexpr SDL_Color COLOR_BARRA_VIDA_GRAVE{140, 80, 8, 255};
constexpr SDL_Color COLOR_BARRA_ENERGIA{230, 200, 30, 255};
constexpr SDL_Color COLOR_LLAMA_VERDE{0, 255, 0, 255};
constexpr SDL_Color COLOR_HUEVO{245, 235, 210, 255};
constexpr SDL_Color COLOR_SANGRE_OSCURA{120, 0, 0, 255};
constexpr SDL_Color COLOR_SANGRE_CLARA{170, 15, 15, 255};
constexpr SDL_Color COLOR_BLANCO{255, 255, 255, 255};
constexpr SDL_Color COLOR_NEGRO{0, 0, 0, 255};

// Programa y red
constexpr char TECLA_SALIDA_SERVER = 'q';
constexpr int ARGC_SERVIDOR = 2;
constexpr int CLIENTE_ARGC = 3;
constexpr int EDITOR_ARGC = 1;
constexpr std::uint8_t RESPUESTA_EXITO = 1;
constexpr std::uint8_t RESPUESTA_ERROR = 0;
constexpr unsigned int MAX_ACCIONES_PENDIENTES = 256;  // limite cola de acciones
constexpr unsigned int MAX_MENSAJES_PENDIENTES = 256;
constexpr float FACTOR_COORDENADA_RED = 100.0F;

// Rutas
constexpr const char* RUTA_DIRECTORIO_MUNDOS = "server/juego_modelo/mundos";
constexpr const char* RUTA_DIRECTORIO_MAPAS = "server/juego_modelo/mapas/estructura/mapas_toml";
constexpr const char* RUTA_DIRECTORIO_PARTIDAS_PERSISTENCIA =
        "server/persistencia/partidas_guardadas";
constexpr const char* NOMBRE_MAPA_INICIAL = "granja";
constexpr const char* NOMBRE_MAPA_DESPERTAR = "interior_cabana";
constexpr const char* RUTA_CONFIG_TILES = "common/config";
constexpr const char* RUTA_CONFIG_JUEGO = "server/configuracion/configuracion_juego.toml";
constexpr const char* RUTA_ENEMIGOS = "client/Assets/Caverns/Enemies/";
constexpr const char* RUTA_JUGADOR = "client/Assets/Characters/Generic/";
constexpr const char* RUTA_ITEMS = "client/Assets/Caverns/items and trap_animation/";
constexpr const char* RUTA_FUENTE = "client/Assets/Fuentes/Iceberg-Regular.ttf";
constexpr const char* RUTA_MINERALES = "client/Assets/Caverns/Mining/ore.png";
constexpr const char* RUTA_NPCS = "client/Assets/Market/NPCs/";
constexpr const char* RUTA_HUEVOS = "client/Assets/Farm/Animals/egg.png";
constexpr const char* RUTA_LECHE = "client/Assets/Farm/Animals/milk.png";
constexpr const char* ARCHIVO_LLAMA = "Skull/fire/fire_skull.png";
constexpr const char* RUTA_ICONO_VIDA = "client/Assets/Misc/icono_corazon.png";
constexpr const char* RUTA_ICONO_ENERGIA = "client/Assets/Misc/icono_rayo.png";
constexpr const char* RUTA_MUEBLE_SET = "client/Assets/Decoraciones_ambiente/Golden_Scroll.png";
constexpr const char* RUTA_CAMA = "client/Assets/Decoraciones_ambiente/cama_1.png";
constexpr const char* RUTA_ICONO = "client/Assets/Misc/settings_icono.png";
constexpr const char* RUTA_MENU = "client/Assets/Misc/menu.png";
constexpr const char* RUTA_BOTON = "client/Assets/Misc/boton.png";
constexpr const char* RUTA_PISTA = "client/Assets/Misc/area_deslizable.png";
constexpr const char* RUTA_PERILLA = "client/Assets/Misc/deslizador.png";
constexpr const char* RUTA_ESTILO_EDITOR = "editor/editor_estilo.css";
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

// Jugador
constexpr std::uint8_t INVENTARIO_JUGADOR_CAPACIDAD = 9;
constexpr std::uint8_t INVENTARIO_COFRE_CAPACIDAD = 30;
constexpr std::uint8_t APILAMIENTO_MAXIMO = 50;
constexpr float COOLDOWN_JUGADOR = 0.4F;
constexpr float RANGO_ACCION_JUGADOR = 24.0F;
constexpr float ANCHO_HITBOX_JUGADOR = 12.0F;
constexpr float ALTO_HITBOX_JUGADOR = 8.0F;
constexpr float MITAD_ANCHO_HITBOX_JUGADOR = ANCHO_HITBOX_JUGADOR / 2;
constexpr float MITAD_ALTO_HITBOX_JUGADOR = ALTO_HITBOX_JUGADOR / 2;
constexpr float OFFSET_VISUAL_PIES_Y = 3.0F;
constexpr std::uint16_t COSTO_ENERGIA_HERRAMIENTA = 2;
constexpr uint16_t COSTO_ENERGIA_POR_ACCION = 5;
constexpr int ORO_INICIAL_MINIMO = 0;
constexpr int ORO_INICIAL_MAXIMO = 100;
constexpr const char* TEXTO_VIDA_GRAVE = "HERIDO (50% DANO)";
constexpr int HUD_ESTADO_TAMANIO_FUENTE = 14;
constexpr int NOMBRE_JUGADOR_TAMANIO_FUENTE = 14;
constexpr int NOMBRE_JUGADOR_OFFSET_Y = 34;
constexpr int NOMBRE_JUGADOR_BORDE = 1;

// Chat
constexpr const char* MSG_JUGADOR_NO_ENCONTRADO = "No se encontró al jugador";
constexpr const char* EMISOR_ERROR = "ERROR";

// Cofres y camas
constexpr const char* EMISOR_COFRE = "Cofre";
constexpr const char* MSG_COFRE_NO_EXISTE = "El cofre no existe.";
constexpr const char* MSG_COFRE_LEJOS = "Estás demasiado lejos del cofre.";
constexpr const char* MSG_COFRE_AJENO = "Este cofre no te pertenece.";
constexpr const char* MSG_COFRE_LLENO = "El cofre está lleno.";
constexpr const char* MSG_COFRE_CASILLERO_INVALIDO =
        "El casillero está vacío o no tiene esa cantidad.";
constexpr const char* MSG_COFRE_RETIRO_INVALIDO =
        "No se pudo retirar: casillero vacío, cantidad inválida o cofre ajeno.";
constexpr const char* MSG_CAMA_AJENA = "Esta cama pertenece a ";
constexpr const char* MSG_COFRE_CAVERNA_VACIO = "Este cofre ya esta vacio.";
constexpr const char* MSG_COFRE_CAVERNA_ENCONTRASTE = "Encontraste ";
constexpr const char* SUFIJO_MONEDAS_ORO = " monedas de oro.";
constexpr const char* MSG_INVENTARIO_LLENO = "Tu inventario esta lleno";

// Trampas
constexpr const char* MSG_TRAMPA = "Es una trampa, cuidado.";


// interacción y decoraciones
constexpr const char* MSG_LEJOS = "Estás demasiado lejos.";
constexpr const char* MSG_LUGAR_OCUPADO = "Ya hay un objeto en ese lugar.";
constexpr const char* MSG_ENCIMA_TUYO = "No podés colocar un objeto encima tuyo.";
constexpr const char* MSG_DECO_COLOCAR_INVALIDO = "No podes colocar esa decoracion en ese lugar.";

// NPCs
constexpr const char* NOMBRE_NPC_MARNIE = "Marnie";
constexpr const char* SALUDO_NPC_MARNIE = "Hola! Soy Marnie, la ganadera del pueblo.";
constexpr const char* NOMBRE_NPC_CLINT = "Clint";
constexpr const char* SALUDO_NPC_CLINT = "Soy Clint, el herrero. Compro todos tus minerales.";
constexpr const char* NOMBRE_NPC_PIERRE = "Pierre";
constexpr const char* SALUDO_NPC_PIERRE =
        "Bienvenido a Pierre's General Store. Semillas y cosechas.";
constexpr const char* NOMBRE_NPC_ROBIN = "Robin";
constexpr const char* SALUDO_NPC_ROBIN = "Hola, soy Robin, la carpintera.";
// Pantalla de fin de día
constexpr int FIN_DIA_TAMANIO_FUENTE = 22;
constexpr int FIN_DIA_ANCHO_MAXIMO_TEXTO = 600;
constexpr int FIN_DIA_ANCHO_BOTON = 140;
constexpr int FIN_DIA_ALTO_BOTON = 48;
constexpr int FIN_DIA_DISTANCIA_AL_CENTRO = 80;
constexpr int ESCALA_ICONO_RELOJ_ARENA = 2;
constexpr const char* FIN_DIA_TEXTO_OK = "OK";
constexpr const char* FIN_DIA_TEXTO_ESPERA = "Esperando a los demás jugadores...";
constexpr const char* FIN_DIA_TEXTO_POR_DEFECTO = "El día terminó.";

// Cultivos y animales
constexpr float VELOCIDAD_VACA = 12;
constexpr float VELOCIDAD_GALLINA = 20;
constexpr std::uint8_t DIAS_PARA_PRODUCIR_LECHE = 2;
constexpr std::uint8_t DIAS_PARA_PRODUCIR_HUEVO = 1;
constexpr int TIEMPO_MIN_HASTA_CAMBIAR_ACCION = 2;
constexpr int TIEMPO_MAX_HASTA_CAMBIAR_ACCION = 5;
constexpr std::uint8_t MAX_VACAS_POR_GRANJA = 5;
constexpr std::uint8_t MAX_GALLINAS_POR_GRANJA = 10;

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
constexpr float TAMANIO_LLAMA = 10.0F;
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
constexpr double ANGULO_SIN_GIRO = 0.0;
constexpr bool LANZALLAMAS_HORIZONTAL_MIRA_A_DERECHA = true;

// Vampiros
constexpr std::uint16_t MULTIPLICADOR_FRENESI = 2;


// HUD
constexpr int HUD_ORO_POSICION_X = 10;
constexpr int HUD_ORO_POSICION_Y = 42;
constexpr int HUD_ORO_LADO_ICONO = 20;
constexpr int HUD_ORO_SEPARACION = 6;
constexpr int HUD_ORO_TAMANIO_FUENTE = 20;
constexpr int BARRA_ALTO = 12;
constexpr int BARRA_ICONO_X = 10;
constexpr int BARRA_ICONO_SEPARACION = 4;
constexpr int BARRA_X = BARRA_ICONO_X + BARRA_ALTO + BARRA_ICONO_SEPARACION;
constexpr int BARRA_VIDA_Y = 10;
constexpr int BARRA_ENERGIA_Y = 26;
constexpr int INVENTARIO_TAMANIO_CASILLERO = 48;
constexpr int INVENTARIO_SEPARACION = 4;
constexpr int INVENTARIO_MARGEN = 8;
constexpr int INVENTARIO_RELLENO_ICONO = 8;
constexpr int INVENTARIO_LADO_ICONO = 32;
constexpr int LADO_PROYECTIL_PANTALLA = 18;

// Animaciones / sprites
constexpr float DURACION_FRAME_ANIMACION = 0.1F;
constexpr float DURACION_FRAME_ACCION_JUGADOR = 0.04F;  // 10 frames = 0.4 s
constexpr const char* CAPA_CUERPO = "base";
constexpr const char* CAPA_HERRAMIENTAS = "tools";
constexpr const char* ESTILO_PELO_JUGADOR = "longhair";
constexpr int ANCHO_BARRA_MAXIMA = 150;
constexpr int LADO_TILE = TAMANIO_TILE * ESCALA_MUNDO;
constexpr int FRAMES_POR_ANIMACION = 4;
constexpr int FRAMES_CALAVERA = 4;
constexpr const char* PREFIJO_FRAMES_CALAVERA = "Skull/Idle/v1/skull_v1_";
constexpr const char* EXTENSION_PNG = ".png";
constexpr float DURACION_FRAME_OBJETO = 0.1F;
constexpr float DURACION_FRAME_DECORACION = 0.15F;
constexpr float SEGUNDOS_ANIMACION_TERMINADA = 1000.0F;
constexpr int FRAMES_MONEDA = 3;
constexpr float DURACION_FRAME_MONEDA = 0.15F;
constexpr int LADO_ITEM_PANTALLA = 20;
constexpr int LADO_MINERAL_SUELO_PANTALLA = 16;
constexpr int MARGEN_ICONO_MINERAL = 3;
constexpr int ANCHO_SPRITE_NPC = 16;
constexpr int ALTO_SPRITE_NPC = 32;
constexpr int ANCHO_SPRITE_CULTIVO = 16;
constexpr int ALTO_SPRITE_CULTIVO = 32;
constexpr int ETAPAS_CULTIVO_COMUN = 6;
constexpr int ETAPAS_PAPA = 7;
constexpr int ORE_CELDA = 32;
constexpr int ORE_GEMA_X = 100;
constexpr int ORE_GEMA_OFFSET_Y = 17;
constexpr int ORE_GEMA_LADO = 10;
constexpr int ORE_FILA_PLATA = 0;
constexpr int ORE_FILA_CARBON = 1;
constexpr int ORE_FILA_LAPISLAZULI = 2;
constexpr int ORE_FILA_ORO = 3;
constexpr std::array<int, FRAMES_POR_ANIMACION> ORDEN_COFRE{1, 0, 3, 2};
constexpr std::array<int, FRAMES_POR_ANIMACION> ORDEN_PINCHES{2, 3, 1, 0};
constexpr std::array<int, FRAMES_POR_ANIMACION> ORDEN_LANZALLAMAS{0, 1, 2, 3};

// Chat
constexpr char PREFIJO_COMANDO_CHAT = '/';
constexpr char PREFIJO_CHAT_PRIVADO = '@';
constexpr const char* MSG_USO_CHAT_PRIVADO = "Uso: @usuario mensaje";
constexpr const char* CMD_CONSULTAR_CATALOGO = "consultar_catalogo";
constexpr const char* CMD_COMPRAR = "comprar";
constexpr const char* CMD_VENDER = "vender";
constexpr const char* MSG_USO_COMPRAR =
        "Uso: /comprar <item> <cantidad>  (por ej /comprar vacas 2)";
constexpr const char* MSG_USO_VENDER =
        "Uso: /vender <item> <cantidad>  (por ej /vender orbe_oro 5)";
constexpr const char* MSG_COMANDO_DESCONOCIDO =
        "Comando desconocido. Probá con /consultar_catalogo, /comprar o /vender";
constexpr const char* MSG_NPC_NO_COMPRA = "No compro eso. Solo compro: ";
constexpr const char* MSG_NPC_NO_COMPRA_NADA = "No compro nada, solo vendo.";
constexpr const char* MSG_CANTIDAD_MAYOR_CERO = "La cantidad debe ser mayor que cero.";
constexpr const char* SEPARADOR_CATEGORIAS = ", ";
constexpr const char* NOMBRE_CATEGORIA_HERRAMIENTA = "herramientas";
constexpr const char* NOMBRE_CATEGORIA_MINERAL = "minerales";
constexpr const char* NOMBRE_CATEGORIA_PRODUCTO_GRANJA = "cultivos y productos de animales";
constexpr const char* NOMBRE_CATEGORIA_SEMILLA = "semillas";
constexpr const char* NOMBRE_CATEGORIA_DECORATIVO = "decoraciones";
constexpr const char* NOMBRE_CATEGORIA_MUEBLE = "muebles";
constexpr const char* NOMBRE_CATEGORIA_ANIMAL = "animales";
constexpr std::uint8_t CANTIDAD_POR_DEFECTO = 1;
constexpr const char* PREFIJO_ORBE = "orbe_";
constexpr int CHAT_TAMANIO_FUENTE = 16;
constexpr int CHAT_ALTO_LINEA = 18;
constexpr int CHAT_MARGEN = 10;
constexpr int CHAT_RELLENO_FONDO = 4;
constexpr int CHAT_ANCHO_PANEL = 480;
constexpr int CHAT_ALTURA_BASE = 80;
constexpr std::size_t CHAT_MAX_LINEAS_VISIBLES = 8;
constexpr std::size_t CHAT_MAX_LINEAS_GUARDADAS = 50;
constexpr std::size_t CHAT_MAX_CARACTERES_LINEA = 60;
constexpr std::size_t CHAT_MAX_CARACTERES_ENTRADA = 90;
constexpr float CHAT_SEGUNDOS_VISIBLE = 10.0F;
constexpr const char* CHAT_PREFIJO_ENTRADA = "> ";
constexpr const char* CHAT_CURSOR = "_";
constexpr unsigned char UTF8_MASCARA_BYTE = 0xC0;
constexpr unsigned char UTF8_BYTE_CONTINUACION = 0x80;

// Reglas del jugador (Server)
constexpr int PROPORCION_ENERGIA_BAJA = 10;
constexpr int PROPORCION_VIDA_GRAVE = 5;
constexpr int DIVISOR_DANIO_VIDA_GRAVE = 2;
constexpr int DIVISOR_VELOCIDAD_ENERGIA_BAJA = 2;
constexpr int DIVISOR_RECUPERACION_INCONSCIENTE = 2;
constexpr float SEGUNDOS_POR_ENERGIA_DEFENSA = 1.0F;
constexpr std::uint16_t COSTO_ENERGIA_DEFENSA = 1;
constexpr float DISTANCIA_INICIAL_OBJETIVO = 100000.0F;

// Partida de prueba (hasta tener las pantallas de crear y unirse)
constexpr const char* NOMBRE_PARTIDA_PRUEBA = "prueba";
constexpr const char* NOMBRE_PERSONAJE_CREADOR = "A";
constexpr const char* NOMBRE_PERSONAJE_INVITADO = "B";
constexpr std::uint8_t MAX_JUGADORES_PRUEBA = 4;

// Decoraciones animadas del mapa
constexpr std::uint32_t ID_DECO_BANDERA = 15;
constexpr std::uint32_t ID_DECO_ANTORCHA_LATERAL = 18;
constexpr std::uint32_t ID_DECO_ANTORCHA_A = 19;
constexpr std::uint32_t ID_DECO_ANTORCHA_B = 20;
constexpr const char* PREFIJO_ANIM_BANDERA = "flag/flag_";
constexpr const char* PREFIJO_ANIM_ANTORCHA_LATERAL = "torch/side_torch_";
constexpr const char* PREFIJO_ANIM_ANTORCHA = "torch/torch_";

// Cultivos
constexpr int ICONO_COSECHA_X = 128;
constexpr int ICONO_COSECHA_Y_FRUTILLA = 16;
constexpr int ICONO_COSECHA_Y_CEBOLLA = 48;
constexpr int ICONO_COSECHA_Y_PAPA = 80;
constexpr int ICONO_COSECHA_Y_CALABAZA = 112;

// Calidad de cosecha
constexpr int CALIDAD_PUNTOS_INICIALES = 5;
constexpr int CALIDAD_PUNTOS_ALTOS = 4;
constexpr int CALIDAD_PUNTOS_MEDIOS = 3;
constexpr int CALIDAD_PUNTOS_BAJOS = 2;
constexpr int CALIDAD_PUNTOS_MINIMOS = 1;
constexpr int TIRADA_MAXIMA = 99;
constexpr int UMBRAL_5_PERFECTA = 50;
constexpr int UMBRAL_5_EXCELENTE = 80;
constexpr int UMBRAL_4_EXCELENTE = 40;
constexpr int UMBRAL_4_INCREIBLE = 80;
constexpr int UMBRAL_3_BUENO = 60;
constexpr int UMBRAL_2_BUENO = 70;

// Mineria (server)

constexpr int ETAPAS_MINERAL = 3;
constexpr int PROBABILIDAD_ROTURA_LAPISLAZULI = 15;
constexpr int PROBABILIDAD_MANADA_ORCOS = 10;
constexpr int ORCOS_POR_GRUPO_MIN = 3;
constexpr int ORCOS_POR_GRUPO_MAX = 6;
constexpr float DISTANCIA_MANADA = 4.0F * TAMANIO_TILE;
constexpr std::uint32_t INICIO_ID_MINERAL = 70000;
constexpr const char* EMISOR_MINA = "Mina";
constexpr const char* MSG_LAPISLAZULI_ROTO = "El lapislazuli se rompio y no obtuviste nada :(";
constexpr const char* MSG_MANADA_ORCOS = "Se acerca una manada de orcos, cuidado!";
constexpr const char* MSG_MINERAL_USAR_PICO = "Debes usar un pico para picar el mineral.";

// Vecinos (dx, dy) alrededor de un pto para poder ubicar grupos de enemigos
constexpr std::array<std::pair<int, int>, 8> VECINOS_GRUPO{
        {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}}};

// Mineria (cliente)
constexpr const char* RUTA_PICO = "client/Assets/Misc/pickaxe.png";
constexpr const char* RUTA_ESPADA = "client/Assets/Misc/sword.png";
constexpr const char* RUTA_PALA = "client/Assets/Misc/shovel.png";
constexpr const char* RUTA_MISC_TOWN = "client/Assets/Misc/town.png";
constexpr const char* RUTA_RELOJ_ARENA = "client/Assets/Misc/sandtimer.png";
constexpr const char* RUTA_CULTIVOS = "client/Assets/Farm/Crops/Spring Crops.png";
constexpr int ICONO_PICO_LADO = 13;
constexpr int ICONO_HERRAMIENTA_LADO = 14;
constexpr int ICONO_LADO = 16;
constexpr int ICONO_REGADERA_X = 672;
constexpr int ICONO_REGADERA_Y = 704;
constexpr int ICONO_SEMILLA_X = 112;
constexpr int ICONO_SEMILLA_Y_FRUTILLA = 16;
constexpr int ICONO_SEMILLA_Y_CEBOLLA = 48;
constexpr int ICONO_SEMILLA_Y_PAPA = 80;
constexpr int ICONO_SEMILLA_Y_CALABAZA = 112;
constexpr int INVENTARIO_TAMANIO_FUENTE = 14;
constexpr int INVENTARIO_MARGEN_CONTADOR = 3;
constexpr int FRAMES_TEMBLOR_ROCA = 8;
constexpr float DURACION_FRAME_TEMBLOR_ROCA = 0.05F;
constexpr std::array<int, FRAMES_TEMBLOR_ROCA> DESPLAZAMIENTO_TEMBLOR_ROCA{3, -3, 3, -2,
                                                                           2, -1, 1, 0};

// Niveles de la caverna
constexpr std::uint32_t NIVELES_CAVERNA = 10;
constexpr std::uint32_t NIVEL_INICIAL_CAVERNA = 1;
constexpr std::uint32_t NIVEL_MINIMO_ORO = 5;
constexpr const char* MSG_SUBIDA_NIVEL = "Subieron al siguiente nivel ";
constexpr const char* EMISOR_CAVERNA = "Caverna";

// Generacion de niveles (cantidades por nivel)
constexpr int ESQUELETOS_MIN = 2;
constexpr int ESQUELETOS_MAX = 4;
constexpr int GRUPOS_ORCOS_MIN = 1;
constexpr int GRUPOS_ORCOS_MAX = 3;
constexpr int PAREJAS_VAMPIROS_MIN = 1;
constexpr int PAREJAS_VAMPIROS_MAX = 2;
constexpr std::size_t CANTIDAD_PAREJA_VAMPIROS = 2;
constexpr int CALAVERAS_POR_NIVEL = 1;
constexpr int PROBABILIDAD_CALAVERA_VERDE = 50;
constexpr int PINCHES_MIN = 5;
constexpr int PINCHES_MAX = 10;
constexpr int LANZALLAMAS_MIN = 5;
constexpr int LANZALLAMAS_MAX = 10;
constexpr int COFRES_ORO_MIN = 1;
constexpr int COFRES_ORO_MAX = 2;
constexpr int CARBON_MIN = 6;
constexpr int CARBON_MAX = 10;
constexpr int LAPISLAZULI_MIN = 3;
constexpr int LAPISLAZULI_MAX = 6;
constexpr int PLATA_MIN = 2;
constexpr int PLATA_MAX = 4;
constexpr int ORO_MIN = 1;
constexpr int ORO_MAX = 2;
constexpr int NIVELES_POR_GRUPO_EXTRA = 4;
constexpr std::uint32_t NIVEL_MINIMO_VAMPIROS = 3;

// Reglas de ubicacion
constexpr int INTENTOS_COLOCACION = 200;
constexpr int RADIO_ZONA_SEGURA_TILES = 6;
constexpr int RADIO_ZONA_ESCALERA_TILES = 3;
constexpr float SEPARACION_GRUPO = 2.0F * TAMANIO_TILE;
constexpr float MARGEN_ENTRE_ENTIDADES = 4.0F;
constexpr float MARGEN_CONTRA_PARED = 8.0F;

// Sangre
constexpr std::uint8_t ALPHA_SANGRE = 220;
constexpr int SANGRE_LADO = 16;
constexpr float SANGRE_DESPLAZAMIENTO_Y = 4.0F;
// Cada mancha = x, y, ancho, alto, 0 = oscura / 1 = clara
constexpr std::array<std::array<int, 5>, 5> SANGRE_MANCHAS{{
        {4, 2, 8, 12, 0},
        {2, 4, 12, 8, 0},
        {3, 3, 10, 10, 0},
        {6, 5, 4, 4, 1},
        {5, 8, 3, 3, 1},
}};

// Regalos
constexpr std::uint8_t CANTIDAD_REGALO = 1;
constexpr const char* EMISOR_REGALO = "Regalo";
constexpr const char* NOMBRE_JUGADOR_DESCONOCIDO = "Un jugador";
constexpr const char* MSG_REGALO_LEJOS =
        "Tenés que acercarte más a ese jugador para regalarle algo.";
constexpr const char* MSG_REGALO_OFERTA = " te ofrece ";
constexpr const char* MSG_REGALO_RESPONDER = ". Presioná Y para aceptar o N para rechazar.";
constexpr const char* MSG_REGALO_ESPERANDO = "Esperando la respuesta de ";
constexpr const char* MSG_REGALO_ACEPTADO = " aceptó tu regalo.";
constexpr const char* MSG_REGALO_RECHAZADO = " rechazó tu regalo.";
constexpr const char* MSG_DECORAR_SOLO_CABANA = "Solo podés decorar el interior de tu cabaña.";

constexpr const char* MSG_REGALO_NO_SE_ENCONTRO_JUGADOR = "No se encontró al jugador destino.";
constexpr const char* MSG_REGALO_JUGADOR_CON_REGALO_PENDIENTE =
        "Ese jugador ya tiene un regalo pendiente de responder.";
constexpr const char* MSG_REGALO_SELECCIONADO_INVALIDO =
        "El casillero seleccionado está vacío o es inválido.";
constexpr const char* MSG_REGALO_HERRAMIENTAS_INVALIDO =
        "Las herramientas de trabajo no se pueden regalar.";
constexpr const char* MSG_REGALO_NO_DISPONIBLE_EN_INV =
        "El regalo ya no esta disponible en tu inventario.";
constexpr const char* MSG_REGALO_NO_DISPONIBLE = "El regalo ya no esta disponible.";
constexpr const char* MSG_REGALO_INVENTARIO_DESTINATARIO_LLENO =
        "Tu inventario esta lleno. No se pudo recibir el regalo.";
constexpr const char* MSG_REGALO_JUGADOR_SIN_SOLICITUD =
        "Este jugador no tiene ningun solicitud de regalo pendiente a responder.";
// Dormir
constexpr std::uint32_t INICIO_ID_CAMA = 100000;
constexpr const char* EMISOR_CABANA = "Cabaña";
constexpr const char* MSG_DORMIR_ACOSTADO =
        "Te acostaste a dormir. El día terminará cuando todos hayan terminado el suyo.";
constexpr const char* MSG_FIN_DIA_TODOS_DESCANSAN =
        "El día terminó porque todos los jugadores están durmiendo. "
        "Cliquea OK para empezar un nuevo día.";

constexpr const char* MSG_FIN_DIA_INCONSCIENTES = "Todos los jugadores quedaron inconscientes."
                                                  "Cliquea Ok para empezar un nuevo día.";

constexpr const char* MSG_FIN_DIA_TIEMPO = "El día terminó. Son las 2:00 AM."
                                           "Cliquee OK para empezar un nuevo día.";

// Panel de dormir (cliente)
constexpr const char* DORMIR_TEXTO_TITULO = "Querés dormir hasta mañana?";
constexpr int DORMIR_TAMANIO_FUENTE = 18;
constexpr int DORMIR_ANCHO_PANEL = 360;
constexpr int DORMIR_ALTO_PANEL = 100;
constexpr int DORMIR_MARGEN_SUPERIOR = 60;
constexpr int DORMIR_RELLENO = 10;
constexpr int DORMIR_LADO_BOTON = 32;
constexpr int DORMIR_SEPARACION_BOTONES = 40;
constexpr std::uint8_t ALPHA_FONDO_DORMIR = 200;

// Panel de regalo (cliente)
constexpr const char* RUTA_ICONO_ACEPTAR = "client/Assets/Misc/confirm.png";
constexpr const char* RUTA_ICONO_RECHAZAR = "client/Assets/Misc/cancel.png";
constexpr const char* REGALO_TEXTO_TITULO = " te ofrece un regalo:";
constexpr const char* REGALO_PREFIJO_CANTIDAD = "x";
constexpr int REGALO_TAMANIO_FUENTE = 18;
constexpr int REGALO_ANCHO_PANEL = 360;
constexpr int REGALO_ALTO_PANEL = 125;
constexpr int REGALO_MARGEN_SUPERIOR = 60;
constexpr int REGALO_RELLENO = 10;
constexpr int REGALO_SEPARACION = 12;
constexpr int REGALO_LADO_ICONO = 32;
constexpr int REGALO_LADO_BOTON = 32;
constexpr int REGALO_SEPARACION_BOTONES = 40;
constexpr std::uint8_t ALPHA_FONDO_REGALO = 200;


// Panel mapa
constexpr const char* RUTA_IMAGEN_GRANJA = "client/Assets/Mapas/mapa_granja.png";
constexpr const char* RUTA_IMAGEN_PUEBLO = "client/Assets/Mapas/mapa_pueblo.png";
constexpr const char* MAPA_GENERAL_TITULO_GRANJA = "Mapa Granja";
constexpr const char* MAPA_GENERAL_TITULO_PUEBLO = "Mapa Pueblo";
constexpr const char* MAPA_GENERAL_SUBTITULO_AYUDA = "Hacé click sobre un mapa para ampliarlo";
constexpr const char* MAPA_GENERAL_TEXTO_VOLVER = "Volver";
constexpr const char* MAPA_GENERAL_TEXTO_CERRAR = "Cerrar";

constexpr int MAPA_GENERAL_ANCHO_MAX = 820;
constexpr int MAPA_GENERAL_ALTO_MAX = 430;
constexpr int MAPA_GENERAL_MARGEN_VENTANA = 60;
constexpr int MAPA_GENERAL_MARGEN_INTERNO = 18;
constexpr int MAPA_GENERAL_ALTO_CABECERA = 46;

constexpr int MAPA_GENERAL_ANCHO_ORIGEN_CABEZA = 16;
constexpr int MAPA_GENERAL_ALTO_ORIGEN_CABEZA = 14;
constexpr int MAPA_GENERAL_DESPLAZAMIENTO_Y_CABEZA = 4;
constexpr float MAPA_GENERAL_ESCALA_CABEZA = 1.2f;

constexpr int MAPA_GENERAL_ANCHO_BOTON = 105;
constexpr int MAPA_GENERAL_ALTO_BOTON = 34;

constexpr int MAPA_GENERAL_FUENTE_TITULO = 26;
constexpr int MAPA_GENERAL_FUENTE_SUBTITULO = 18;
constexpr std::uint8_t ALPHA_FONDO_MAPA_GENERAL = 150;

// Cheats
constexpr char PREFIJO_CHEAT_CHAT = '#';
constexpr const char* CMD_CHEAT_AGREGAR = "agregar";
constexpr const char* CMD_CHEAT_QUITAR = "quitar";
constexpr const char* CMD_CHEAT_COMPLETAR = "completar";
constexpr const char* CMD_CHEAT_CUIDAR = "cuidar";
constexpr const char* CHEAT_ORO = "oro";
constexpr const char* CHEAT_VIDA = "vida";
constexpr const char* CHEAT_ENERGIA = "energia";
constexpr const char* CHEAT_ENERGIA_CON_TILDE = "energía";
constexpr const char* CHEAT_PELEA = "pelea";
constexpr const char* CHEAT_MINERALES = "minerales";
constexpr const char* CHEAT_CULTIVOS = "cultivos";
constexpr const char* CHEAT_ANIMALES = "animales";
constexpr const char* CHEAT_NIVEL = "nivel";
constexpr const char* CHEAT_DIA = "dia";
constexpr const char* EMISOR_CHEAT = "Cheat";
constexpr const char* MSG_USO_CHEAT =
        "Uso: #agregar|#quitar <oro|vida|energia> <cantidad>, #completar "
        "<pelea|minerales|cultivos|animales|dinero|todos|nivel>, #cuidar <cultivos|animales>";
constexpr const char* MSG_CHEAT_DESCONOCIDO =
        "Cheat desconocido. Probá con #agregar, #quitar, #completar o #cuidar";
constexpr const char* MSG_CHEAT_SOLO_ADMIN =
        "Solo el administrador de la partida puede usar cheats.";
constexpr const char* MSG_CHEAT_APLICADO = "Cheat aplicado.";
constexpr const char* MSG_CHEAT_SET_YA_COMPLETO = "Ese set ya está completo.";
constexpr const char* MSG_CHEAT_SIN_NIVEL =
        "Tenés que estar en la mazmorra y no en su último nivel para pasar de nivel.";
constexpr const char* MSG_CHEAT_FUERA_DE_GRANJA =
        "Tenés que estar en tu granja para usar este cheat.";
constexpr std::uint32_t CANTIDAD_MAXIMA_CHAT = 1000000000;
constexpr const char* MSG_CANTIDAD_INVALIDA =
        "La cantidad tiene que ser un número entero mayor que cero.";
constexpr const char* MSG_CANTIDAD_MAXIMA = "La cantidad máxima permitida es ";
constexpr const char* MSG_CHEAT_CANTIDAD = "La cantidad del cheat debe estar entre 1 y ";
constexpr const char* MSG_CHEAT_INVALIDO = "Cheat invalido.";
constexpr const char* CHEAT_DINERO = "dinero";
constexpr const char* CHEAT_TODOS = "todos";

// Centro comunitario
constexpr std::size_t CANTIDAD_SETS = 5;
constexpr std::uint32_t INICIO_ID_MUEBLE_SET = 80000;
constexpr std::uint32_t DIVISOR_PORCENTAJE = 100;
constexpr std::uint32_t PORCENTAJE_PRECIO_NORMAL = 100;
constexpr std::uint32_t PORCENTAJE_DESCUENTO_MERCADO = 50;
constexpr std::uint32_t PORCENTAJE_VENTA_DOBLE = 200;
constexpr std::uint32_t PORCENTAJE_MEJORA_PELEA = 25;
constexpr float ESCALA_MUEBLE_SET = 0.5F;

constexpr std::size_t ITEMS_CATALOGO_DEL_DIA = 7;

// Requisitos de cada set
constexpr std::uint32_t SET_CULTIVO_REQUERIDO = 3;
constexpr std::uint32_t SET_CARBON_REQUERIDO = 10;
constexpr std::uint32_t SET_LAPISLAZULI_REQUERIDO = 7;
constexpr std::uint32_t SET_PLATA_REQUERIDA = 5;
constexpr std::uint32_t SET_ORO_REQUERIDO = 3;
constexpr std::uint32_t SET_LECHE_REQUERIDA = 5;
constexpr std::uint32_t SET_HUEVOS_REQUERIDOS = 10;
constexpr std::uint32_t SET_MONEDAS_REQUERIDAS = 10000;
constexpr std::uint32_t PELEA_ESQUELETOS_REQUERIDOS = 3;
constexpr std::uint32_t PELEA_VAMPIROS_REQUERIDOS = 2;
constexpr std::uint32_t PELEA_ORCOS_REQUERIDOS = 4;
constexpr std::uint32_t PELEA_CALAVERAS_REQUERIDAS = 1;
constexpr std::size_t INDICE_REQ_PELEA_ESQUELETOS = 0;
constexpr std::size_t INDICE_REQ_PELEA_VAMPIROS = 1;
constexpr std::size_t INDICE_REQ_PELEA_ORCOS = 2;
constexpr std::size_t INDICE_REQ_PELEA_CALAVERAS = 3;
constexpr std::uint32_t SIN_GRUPO = 0;
constexpr std::uint32_t PRIMER_ID_GRUPO_ORCOS = 1;
constexpr std::uint32_t INICIO_ID_GRUPO_MANADA = 1000;
constexpr std::uint32_t SIN_SALA_ESQUELETO = 0;

// Premios
constexpr std::uint32_t PREMIO_METALES_ORO = 500;
constexpr std::uint8_t PREMIO_SEMILLAS_POR_TIPO = 5;
constexpr std::uint8_t PREMIO_VACAS = 1;
constexpr std::uint8_t PREMIO_GALLINAS = 2;

// Granja

constexpr const char* MSG_GALLINAS_HUEVOS =
        "Las gallinas dejan sus huevos en el suelo, caminá sobre ellos para recogerlos.";
constexpr const char* MSG_VACA_SIN_LECHE = "Esta vaca todavía no tiene leche para entregar.";
constexpr const char* MSG_SIN_ESPACIO = "No tenés espacio en el inventario.";
constexpr const char* MSG_SOLO_CAVAR_EN_GRANJA = "Solo podés cavar en la granja.";
constexpr const char* MSG_SUELO_NO_CAVABLE = "Este suelo no se puede cavar.";
constexpr const char* MSG_NO_SE_PUEDE_CAVAR = "No se puede cavar.";
constexpr const char* MSG_SOLO_PLANTAR_EN_GRANJA = "Solo podés plantar en la granja.";
constexpr const char* MSG_PREPARAR_TERRENO = "Primero tenés que preparar el terreno con la pala.";
constexpr const char* MSG_LEJOS_PARA_PLANTAR = "Estás demasiado lejos para plantar.";
constexpr const char* MSG_YA_PLANTADO = "Ya hay algo plantado en este lugar.";
constexpr const char* MSG_CULTIVO_NO_LISTO = "Este cultivo todavia no esta listo para cosechar.";
constexpr const char* MSG_CULTIVO_YA_LISTO = "Este cultivo ya esta listo para cosechar.";
constexpr const char* MSG_CULTIVO_YA_REGADO = "Este cultivo ya tiene todos los riegos de hoy.";
constexpr const char* EMISOR_GRANJA = "Granja";
constexpr const char* MSG_COSECHA_PREFIJO = "Cosechaste una ";
constexpr const char* MSG_CALIDAD_PREFIJO = " de calidad ";
constexpr const char* NOMBRE_CALIDAD_BASE = "base";
constexpr const char* NOMBRE_CALIDAD_BUENO = "buena";
constexpr const char* NOMBRE_CALIDAD_EXCELENTE = "excelente";
constexpr const char* NOMBRE_CALIDAD_INCREIBLE = "increíble";
constexpr const char* NOMBRE_CALIDAD_PERFECTA = "perfecta";


// Comercio
constexpr const char* EMISOR_MARNIE = "Marnie";
constexpr const char* PREFIJO_COMANDOS_NPC = "\nComandos:";
constexpr const char* CMD_NPC_COMPRA = " /consultar_catalogo, /comprar <item> <cantidad>";
constexpr const char* CMD_NPC_VENTA = " /vender <item> <cantidad>";
constexpr const char* PREFIJO_CATALOGO_NPC = "Catálogo de ";
constexpr const char* SEPARADOR_PRECIO_CATALOGO = ": $";
constexpr const char* MSG_ACERCARSE_COMERCIANTE =
        "Acercate a un comerciante y hacele click para hablarle.";
constexpr const char* MSG_OBJETO_INEXISTENTE = "No existe ese objeto.";
constexpr const char* MSG_SOLO_MARNIE_VENDE_ANIMALES = "Solamente Marnie vende animales.";
constexpr const char* MSG_SOLO_MARNIE_COMPRA_ANIMALES = "Solamente Marnie compra animales.";
constexpr const char* MSG_LIMITE_ANIMALES_GRANJA =
        "No podes comprar esa cantidad. Revisa el limite de animales de tu granja.";
constexpr const char* MSG_SIN_ESPACIO_GRANJA = "No hay suficiente espacio libre en la granja.";
constexpr const char* MSG_ANIMALES_INSUFICIENTES =
        "No tenes suficientes animales de esa especie en la granja.";
constexpr const char* MSG_ORO_INSUFICIENTE_PREFIJO = "No tenes suficiente oro. Necesitas ";
constexpr const char* MSG_COMPRA_PREFIJO = "Compra exitosa: ";
constexpr const char* MSG_VENTA_PREFIJO = "Venta exitosa: ";
constexpr const char* MSG_ANIMALES_POR = " animales por ";
constexpr const char* MSG_MONEDAS_SUFIJO = " monedas.";
constexpr const char* MSG_NPC_NO_VENDE_NADA = "No vendo nada, solo compro.";
constexpr const char* MSG_NPC_NO_VENDE_PREFIJO = "No vendo '";
constexpr const char* MSG_NPC_NO_VENDE_SUFIJO = "'. Probá con /consultar_catalogo.";
constexpr const char* MSG_NPC_OBJETO_DESCONOCIDO_PREFIJO = "No conozco ningún objeto llamado '";
constexpr const char* MSG_NPC_ORO_INSUFICIENTE_PREFIJO = "No te alcanza el oro: necesitás ";
constexpr const char* MSG_NPC_ITEMS_INSUFICIENTES_PREFIJO = "No tenés ";
constexpr const char* SEPARADOR_CANTIDAD_ITEM = " x ";
constexpr const char* MSG_PREFIJO_POR = " por ";
constexpr const char* SEPARADOR_DE = " de ";


// Textos
constexpr const char* NOMBRE_SET_CULTIVOS = "Set de cultivos";
constexpr const char* NOMBRE_SET_METALES = "Set de metales";
constexpr const char* NOMBRE_SET_ANIMALES = "Set de productos animales";
constexpr const char* NOMBRE_SET_PELEA = "Set de pelea";
constexpr const char* NOMBRE_SET_DINERO = "Set de dinero";
constexpr const char* REQ_PELEA_ESQUELETOS = "Esqueletos derrotados en salas consecutivas";
constexpr const char* REQ_PELEA_VAMPIROS = "Vampiros derrotados de la misma pareja";
constexpr const char* REQ_PELEA_ORCOS = "Orcos derrotados del mismo grupo";
constexpr const char* REQ_PELEA_CALAVERAS = "Calaveras sobrevividas sin recibir daño";
constexpr const char* REQ_MONEDAS = "Monedas de oro";
constexpr const char* SUFIJO_CALIDAD_ALTA = " (increible o perfecta)";
constexpr const char* SUFIJO_SET_COMPLETO = " (COMPLETADO)";
constexpr const char* NOMBRE_ITEM_MONEDAS = "monedas";
constexpr const char* EMISOR_CENTRO = "Centro Comunitario";
constexpr const char* MSG_MUEBLE_SET =
        "Mueble del Centro Comunitario. Comandos: /consultar_set, /agregar <item> <cantidad>";
constexpr const char* MSG_SET_SIN_MUEBLE =
        "Primero hacé click en un mueble del Centro Comunitario.";
constexpr const char* MSG_SET_LEJOS = "Estás muy lejos del mueble. Acercate y hacele click.";
constexpr const char* MSG_SET_YA_COMPLETO = "Este set ya está completo.";
constexpr const char* MSG_SET_SE_COMPLETA_PELEANDO = "Este set se completa peleando, no se dona.";
constexpr const char* MSG_SET_NO_SIRVE =
        "No tenés eso, no sirve para este set o ya está completo ese requisito.";
constexpr const char* MSG_SET_DONO = " donó ";
constexpr const char* MSG_SET_COMPLETADO = "Set completado! Todos reciben su premio: ";
constexpr const char* MSG_USO_AGREGAR_SET =
        "Uso: /agregar <item> <cantidad> (por ej /agregar papa 3 o /agregar monedas 500)";
constexpr const char* CMD_AGREGAR_SET = "agregar";
constexpr const char* CMD_CONSULTAR_SET = "consultar_set";

// Nombres de los sets en los archivos de mapa
constexpr const char* ARCHIVO_SET_CULTIVOS = "cultivos";
constexpr const char* ARCHIVO_SET_METALES = "metales";
constexpr const char* ARCHIVO_SET_ANIMALES = "animales";
constexpr const char* ARCHIVO_SET_PELEA = "pelea";
constexpr const char* ARCHIVO_SET_DINERO = "dinero";

// Pantalla de felicitaciones
constexpr const char* FELICITACIONES_TITULO = "Felicitaciones!";
constexpr const char* FELICITACIONES_TEXTO = "Completaron el Centro Comunitario. Fin del juego.";
constexpr const char* FELICITACIONES_BOTON = "Volver al inicio";
constexpr int FELICITACIONES_TAMANIO_TITULO = 48;
constexpr int FELICITACIONES_TAMANIO_TEXTO = 24;
constexpr int FELICITACIONES_ANCHO_BOTON = 240;
constexpr int FELICITACIONES_ALTO_BOTON = 52;
constexpr int FELICITACIONES_DISTANCIA_TITULO = 70;
constexpr int FELICITACIONES_DISTANCIA_BOTON = 90;
constexpr std::uint8_t ALPHA_PANTALLA_FELICITACIONES = 235;

// Lobby
constexpr const char* MSG_COMENZAR_SIN_EXITO =
        "No se puede comenzar una partida sin una respuesta exitosa del lobby";
constexpr const char* MSG_ERROR_CREAR_PARTIDA = "No se pudo crear la partida";
constexpr const char* MSG_ERROR_UNIRSE_PARTIDA = "No se pudo unir a la partida, revisá el código";
constexpr const char* MSG_CODIGO_INVALIDO = "Código de partida inválido";
constexpr const char* TITULO_DIALOGO_CODIGO = "Unirse a partida";
constexpr const char* ETIQUETA_DIALOGO_CODIGO = "Código de la partida:";
constexpr const char* EMISOR_MULTIPLAYER = "Multiplayer";
constexpr const char* MSG_CODIGO_MULTIPLAYER = "Código para invitar jugadores: ";
constexpr const char* CMD_CODIGO = "codigo";
constexpr const char* MSG_CODIGO_SOLO_ADMIN = "Solo quien creó la partida puede ver el código.";

// Audio
constexpr const char* RUTA_MUSICA_LOBBY = "client/Assets/Audio/Musica/lobby.wav";
constexpr const char* RUTA_MUSICA_GRANJA = "client/Assets/Audio/Musica/granja.ogg";
constexpr const char* RUTA_MUSICA_PUEBLO = "client/Assets/Audio/Musica/pueblo.ogg";
constexpr const char* RUTA_MUSICA_CAVERNA = "client/Assets/Audio/Musica/caverna.ogg";
constexpr const char* RUTA_SFX_GALLINA = "client/Assets/Audio/Efectos/gallina.wav";
constexpr const char* RUTA_SFX_VACA = "client/Assets/Audio/Efectos/vaca.wav";
constexpr const char* RUTA_SFX_PASOS = "client/Assets/Audio/Efectos/pasos.wav";
constexpr const char* RUTA_SFX_ATACAR = "client/Assets/Audio/Efectos/atacar.wav";
constexpr const char* RUTA_SFX_PICAR = "client/Assets/Audio/Efectos/picar.wav";
constexpr const char* RUTA_SFX_REGAR = "client/Assets/Audio/Efectos/regar.wav";
constexpr const char* RUTA_SFX_CAVAR = "client/Assets/Audio/Efectos/cavar.wav";
constexpr const char* RUTA_SFX_RECIBIR_GOLPE_CALAVERA =
        "client/Assets/Audio/Efectos/recibir_golpe_calavera.wav";
constexpr const char* RUTA_SFX_RECIBIR_GOLPE_ENEMIGO =
        "client/Assets/Audio/Efectos/recibir_golpe_enemigo.wav";
constexpr const char* RUTA_SFX_MORIR = "client/Assets/Audio/Efectos/morir.wav";
constexpr const char* RUTA_SFX_FIN_DIA = "client/Assets/Audio/Efectos/fin_dia.wav";
constexpr const char* RUTA_SFX_VICTORIA = "client/Assets/Audio/Efectos/victoria.wav";
constexpr const char* RUTA_SFX_ABRIR_COFRE = "client/Assets/Audio/Efectos/abrir_cofre.wav";
constexpr const char* RUTA_SFX_ABRIR_DIALOGO_TEXTO =
        "client/Assets/Audio/Efectos/abrir_dialogo_texto.wav";
constexpr const char* RUTA_SFX_CERRAR_DIALOGO_TEXTO =
        "client/Assets/Audio/Efectos/cerrar_dialogo_texto.wav";
constexpr const char* RUTA_SFX_CAMBIAR_ITEM_INVENTARIO =
        "client/Assets/Audio/Efectos/cambiar_item_inventario.wav";
constexpr const char* RUTA_SFX_COMPLETAR_UN_SET =
        "client/Assets/Audio/Efectos/completar_un_set.wav";
constexpr const char* RUTA_SFX_COMPRAR = "client/Assets/Audio/Efectos/comprar.wav";
constexpr const char* RUTA_SFX_VENDER = "client/Assets/Audio/Efectos/vender.wav";
constexpr const char* RUTA_SFX_RECIBIR_REGALO = "client/Assets/Audio/Efectos/recibir_regalo.wav";
constexpr const char* RUTA_SFX_REGALAR = "client/Assets/Audio/Efectos/regalar.wav";
constexpr const char* RUTA_SFX_MUERTE_ESQUELETO =
        "client/Assets/Audio/Efectos/muerte_esqueleto.wav";
constexpr const char* NOMBRE_MAPA_GRANJA = "granja";
constexpr const char* NOMBRE_MAPA_INTERIOR_CABANA = "interior_cabana";
constexpr const char* NOMBRE_MAPA_PUEBLO = "pueblo";
constexpr const char* NOMBRE_MAPA_CENTRO_COMUNITARIO = "centro_comunitario";
constexpr const char* NOMBRE_MAPA_CAVERNA = "caverna";
constexpr int AUDIO_TAMANIO_BUFFER = 2048;
constexpr int AUDIO_CANALES_MEZCLA = 16;
constexpr int CANAL_CUALQUIERA = -1;
constexpr int SIN_REPETICIONES = 0;
constexpr int SIN_CANAL = -1;
constexpr int REPETIR_INFINITAMENTE = -1;
constexpr int VOLUMEN_MAXIMO_PORCENTAJE = 100;
constexpr int VOLUMEN_INICIAL_MUSICA = 50;
constexpr int VOLUMEN_INICIAL_EFECTOS = 70;
constexpr float SEGUNDOS_ENTRE_PASOS = 0.35f;
constexpr const char* MSG_AUDIO_NO_DISPONIBLE = "Audio desactivado: ";
constexpr const char* MSG_AUDIO_NO_CARGO = "No se pudo cargar el sonido ";

// decoraciones
constexpr std::uint32_t INICIO_ID_DECORACION = 90000;
constexpr const char* RUTA_DECO_BARRIL_ARMAS =
        "client/Assets/Decoraciones_catalogo/spr_deco_barrel_swords.png";
constexpr const char* RUTA_DECO_FLOR_1 =
        "client/Assets/Decoraciones_catalogo/spr_deco_flowers_house_01.png";
constexpr const char* RUTA_DECO_FLOR_2 =
        "client/Assets/Decoraciones_catalogo/spr_deco_flowers_house_02.png";
constexpr const char* RUTA_DECO_CUADRO_1 =
        "client/Assets/Decoraciones_catalogo/spr_deco_picture_01.png";
constexpr const char* RUTA_DECO_CUADRO_2 =
        "client/Assets/Decoraciones_catalogo/spr_deco_picture_02.png";
constexpr const char* RUTA_DECO_PINO = "client/Assets/Decoraciones_catalogo/sprite_256_639.png";
constexpr const char* RUTA_DECO_ESTATUA_ESQUELETO =
        "client/Assets/Decoraciones_catalogo/sprite_385_639.png";
constexpr const char* RUTA_DECO_CUADRO_3 = "client/Assets/Decoraciones_catalogo/sprite_480_918.png";
constexpr const char* RUTA_DECO_ESTATUA_GATO =
        "client/Assets/Decoraciones_catalogo/sprite_514_31.png";
constexpr const char* RUTA_DECO_CUADRO_CALAMAR =
        "client/Assets/Decoraciones_catalogo/sprite_564_145.png";
constexpr const char* RUTA_DECO_ESTATUA = "client/Assets/Decoraciones_catalogo/statue.png";
constexpr int ID_SIN_TILE = 0;
constexpr int MARGEN_CULLING_TILES = 8;
constexpr int CAMA_ANCHO_EN_TILES = 2;
constexpr int CAMA_ALTO_ZONA_EN_TILES = 4;

// Ventana y renderer
constexpr int INDICE_DRIVER_POR_DEFECTO = -1;
constexpr const char* MSG_RENDER_POR_SOFTWARE =
        "No se pudo crear el renderer acelerado, se usa el de software: ";

// Lobby
constexpr std::uint8_t MAX_JUGADORES_PARTIDA_NUEVA = 4;

// Colocar objetos (decoraciones y cofres)
constexpr const char* MSG_DECORAR_NO_PERMITIDO =
        "Solo podés decorar tu granja y el interior de tu cabaña.";
constexpr const char* MSG_COFRE_SOLO_GRANJA = "Los cofres solo se pueden colocar en tu granja.";
constexpr const char* MSG_COLOCAR_INVALIDO = "No podés colocar eso en ese lugar.";
constexpr const char* MSG_COLOCAR_LEJOS = "Estás demasiado lejos para colocar eso.";

// Corrales de la granja (en tiles)
constexpr std::uint16_t CORRAL_GALLINAS_X_MIN = 3;
constexpr std::uint16_t CORRAL_GALLINAS_X_MAX = 14;
constexpr std::uint16_t CORRAL_VACAS_X_MIN = 17;
constexpr std::uint16_t CORRAL_VACAS_X_MAX = 34;
constexpr std::uint16_t CORRAL_Y_MIN = 39;
constexpr std::uint16_t CORRAL_Y_MAX = 43;

// Filas de cada cultivo
constexpr int FILA_CULTIVO_FRUTILLA = 0;
constexpr int FILA_CULTIVO_CEBOLLA = 1;
constexpr int FILA_CULTIVO_PAPA = 2;
constexpr int FILA_CULTIVO_CALABAZA = 3;

// Animales (cliente)
constexpr const char* RUTA_VACA = "client/Assets/Farm/Animals/Female Cow Brown.png";
constexpr const char* RUTA_GALLINA = "client/Assets/Farm/Animals/Chicken Blonde Green.png";
constexpr float DURACION_FRAME_ANIMAL = 0.15F;
constexpr int FRAMES_ANIMAL = 4;
constexpr int LADO_SPRITE_VACA = 32;
constexpr int LADO_SPRITE_GALLINA = 16;
constexpr float ANCHO_HITBOX_VACA = 22.0F;
constexpr float ALTO_HITBOX_VACA = 16.0F;
constexpr int OFFSET_VISUAL_VACA_X =
        (LADO_SPRITE_VACA - static_cast<int>(ANCHO_HITBOX_VACA)) / 2;  // 4 px
constexpr int OFFSET_VISUAL_VACA_Y =
        LADO_SPRITE_VACA - static_cast<int>(ALTO_HITBOX_VACA) - 2;  // 14 px
constexpr float ANCHO_HITBOX_GALLINA = 16.0F;
constexpr float ALTO_HITBOX_GALLINA = 16.0F;
constexpr int FILA_ANIMAL_LATERAL = 0;
constexpr int FILA_VACA_ABAJO = 1;
constexpr int FILA_VACA_ARRIBA = 2;
constexpr int FILA_GALLINA_VERTICAL = 1;

// Cofre
constexpr const char* RUTA_ICONO_COFRE =
        "client/Assets/Caverns/items and trap_animation/chest/chest_1.png";
constexpr const char* RUTA_COFRE_CERRADO =
        "client/Assets/Caverns/items and trap_animation/chest/chest_1.png";
constexpr const char* COFRE_TEXTO_TITULO = "Cofre";
constexpr const char* COFRE_TEXTO_AYUDA =
        "Click: retirar | Click en tu barra: guardar | Esc: cerrar";
constexpr int COFRE_RELLENO = 12;
constexpr int COFRE_ALTO_ENCABEZADO = 28;
constexpr int COFRE_ALTO_PIE = 24;
constexpr int COFRE_TAMANIO_FUENTE = 16;
constexpr int COFRE_MARGEN_SUPERIOR = 40;
constexpr std::uint8_t ALPHA_FONDO_COFRE = 220;
constexpr int COFRE_COLUMNAS = 10;
constexpr int COFRE_FILAS = 3;
constexpr int COFRE_MARGEN_TITULO = 28;
constexpr const char* COFRE_TITULO_PANEL =
        "Cofre (Click izq: 1 unidad | Click der: todo | ESC: cerrar)";


// Paredes (server)
constexpr int ID_SUELO_PARED_MIN = 186;
constexpr int ID_SUELO_PARED_MAX = 246;
#endif
