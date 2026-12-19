#ifndef DEFINICIONES_DE_MAPA_H
#define DEFINICIONES_DE_MAPA_H

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "common/common_constantes.h"

using matriz = std::vector<std::vector<int>>;

constexpr const char* RUTA_DEFAULT = "editor/mapas";
constexpr const char* EXTENSION_MAPA = ".toml";
constexpr int TAMANIO_MINIMO_MAPA = 10;   // ancho y alto minimos, en tiles
constexpr int TAMANIO_MAXIMO_MAPA = 500;  // ancho y alto maximos, en tiles

constexpr std::array<const char*, 5> NOMBRES_TIPO_MAPA = {
        "Granja", "Pueblo", "Caverna", "Interior cabaña", "Interior casa del pueblo"};
constexpr int CANTIDAD_TIPOS_MAPA = static_cast<int>(NOMBRES_TIPO_MAPA.size());

// Los 5 mapas que forman un mundo (los nombres son los que busca el servidor)
constexpr int CANTIDAD_MAPAS_MUNDO = 5;
enum IndiceMapa : int { MAPA_GRANJA = 0, MAPA_CABANA, MAPA_PUEBLO, MAPA_CENTRO, MAPA_CAVERNA };
constexpr std::array<const char*, CANTIDAD_MAPAS_MUNDO> NOMBRES_MAPAS_MUNDO = {
        NOMBRE_MAPA_GRANJA, NOMBRE_MAPA_INTERIOR_CABANA, NOMBRE_MAPA_PUEBLO,
        NOMBRE_MAPA_CENTRO_COMUNITARIO, NOMBRE_MAPA_CAVERNA};
constexpr std::array<const char*, CANTIDAD_MAPAS_MUNDO> TITULOS_MAPAS_MUNDO = {
        "Granja", "Interior cabaña", "Pueblo", "Centro comunitario", "Caverna"};
// Posicion en NOMBRES_TIPO_MAPA que le corresponde a cada mapa del mundo
constexpr std::array<int, CANTIDAD_MAPAS_MUNDO> TIPOS_MAPAS_MUNDO = {0, 3, 1, 4, 2};
// Una cama por jugador: igual a max_jugadores de configuracion_juego.toml
constexpr int CAMAS_MINIMAS_MUNDO = 4;

enum class Capa : int {
    SUELO = 0,
    SUELO_DETALLES = 1,
    DECORACION_AMBIENTE = 2,
    TECHO = 3,
};
constexpr int CANTIDAD_CAPAS = 4;
constexpr std::array<const char*, CANTIDAD_CAPAS> NOMBRES_CAPA = {"suelo", "suelo_detalles",
                                                                  "decoracion_ambiente", "techo"};

struct Aparicion {
    int x = 0, y = 0;
};

struct Portal {
    int x = 0, y = 0;
    int ancho = 1, alto = 1;
    std::string destino;  // nombre del mapa destino
    int destino_x = 0, destino_y = 0;
    bool escalera = false;
};

constexpr std::array<const char*, 4> TIPOS_ENEMIGO = {"esqueleto", "orco", "calavera", "vampiro"};
constexpr std::array<const char*, 2> TIPOS_LLAMA = {"azul", "verde"};
struct Enemigo {
    std::string tipo = "esqueleto";  // TIPOS_ENEMIGO
    int x = 0, y = 0;
    std::string llama = "azul";                 // TIPOS_LLAMA
    std::optional<std::pair<int, int>> pareja;  // solo para vampiros
};

constexpr std::array<const char*, 2> TIPOS_TRAMPA = {"pinches", "lanzallamas"};
struct Trampa {
    std::string tipo = "pinches";  // TIPOS_TRAMPA
    int x = 0, y = 0;
};

struct CofreOro {
    int x = 0, y = 0;
};

constexpr std::array<const char*, 4> TIPOS_MINERAL = {"carbon", "lapislazuli", "plata", "oro"};
struct Mineral {
    std::string tipo = "carbon";  // TIPOS_MINERAL
    int x = 0, y = 0;
};

constexpr std::array<const char*, 4> TIPOS_NPC = {"marnie", "clint", "pierre", "robin"};
struct NPC {
    std::string tipo = "marnie";  // TIPOS_NPC
    int x = 0, y = 0;
};

struct Cama {
    int x = 0, y = 0;
    int ancho = 1, alto = 1;
};

constexpr std::array<const char*, 5> SETS_COMUNITARIOS = {"dinero", "metales", "animales",
                                                          "cultivos", "pelea"};
struct SetComunitario {
    std::string set = "dinero";  // SETS_COMUNITARIOS
    int x = 0, y = 0;
    int ancho = 1, alto = 1;
};

struct Mapa {
    std::string nombre;
    int tipo = 0;
    int ancho = 0;
    int alto = 0;
    std::array<matriz, CANTIDAD_CAPAS> tiles;
    std::vector<Aparicion> apariciones;
    std::vector<Portal> portales;
    std::vector<Enemigo> enemigos;
    std::vector<Trampa> trampas;
    std::vector<CofreOro> cofres_oro;
    std::vector<Mineral> minerales;
    std::vector<NPC> npcs;
    std::vector<Cama> camas;
    std::vector<SetComunitario> sets_comunitarios;
};

#endif
