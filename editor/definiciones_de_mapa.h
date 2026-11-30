#ifndef DEFINICIONES_DE_MAPA_H
#define DEFINICIONES_DE_MAPA_H

#include <utility>
#include <optional>
#include <string>
#include <cstdint>
#include <array>
#include <vector>

constexpr const char* RUTA_DEFAULT = "editor/mapas";
constexpr const char* EXTENSION_MAPA = ".toml";
constexpr int TAMANIO_MAXIMO_MAPA = 500;  //ancho y alto maximos, en tiles

constexpr std::array<const char*, 5> NOMBRES_TIPO_MAPA =
    {"Granja", "Pueblo", "Caverna", "Interior cabaña", "Interior casa del pueblo"};
constexpr std::array<const char*, 4> TIPOS_ENEMIGO =
    {"esqueleto", "orco", "calavera", "vampiro"};
constexpr std::array<const char*, 2> TIPOS_LLAMA = {"azul", "verde"};
constexpr std::array<const char*, 2> TIPOS_TRAMPA = {"pinches", "lanzallamas"};
constexpr std::array<const char*, 4> TIPOS_MINERAL = {"carbon", "lapislazuli", "plata", "oro"};
constexpr std::array<const char*, 4> TIPOS_NPC = {"marnie", "clint", "pierre", "robin"};
constexpr std::array<const char*, 5> SETS_COMUNITARIOS =
    {"dinero", "metales", "animales", "cultivos", "pelea"};

using matriz = std::vector<std::vector<int>>;

enum class Capa: int {
    SUELO = 0,
    SUELO_DETALLES = 1,
    DECORACION_AMBIENTE = 2,
    TECHO = 3,
};
constexpr int CANTIDAD_CAPAS = 4;

struct Aparicion {
    int x = 0, y = 0;
};

struct Portal {
    int x = 0, y = 0;
    int ancho = 1, alto = 1;
    std::string destino;  //nombre del mapa destino
    int destino_x = 0, destino_y = 0;
    bool escalera = false;
};

struct Enemigo {
    std::string tipo = "esqueleto"; //TIPOS_ENEMIGO
    int x = 0, y = 0;
    std::string llama = "azul"; //TIPOS_LLAMA
    std::optional<std::pair<int, int>> pareja; //solo para vampiros
};

struct Trampa {
    std::string tipo = "pinches"; //TIPOS_TRAMPA
    int x = 0, y = 0;
};

struct CofreOro {
    int x = 0, y = 0;
};

struct Mineral {
    std::string tipo = "carbon"; //TIPOS_MINERAL
    int x = 0, y = 0;
};

struct NPC {
    std::string tipo = "marnie"; //TIPOS_NPC
    int x = 0, y = 0;
};

struct Cama {
    int x = 0, y = 0;
    int ancho = 1, alto = 1;
};

struct SetComunitario {
    std::string set = "dinero"; //SETS_COMUNITARIOS
    int x = 0, y = 0;
    int ancho = 1, alto = 1;
};

#endif
