#ifndef CATALOGO_MUNDOS_H
#define CATALOGO_MUNDOS_H

#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

#include "server/juego_modelo/mapas/estructura/mapa.h"
#include "server/juego_modelo/mapas/gestores/gestor_mapas.h"

constexpr const char* NOMBRE_MUNDO_POR_DEFECTO = "default_valley";

// Mundos disponibles para crear una partida. Un mundo es una carpeta dentro del directorio de
// mundos; el nombre de la carpeta es el nombre del mundo y los .toml que contiene son sus mapas.
// Para agregar un mundo alcanza con crear una carpeta nueva con sus mapas adentro.
//
// Los mundos invalidos (mapas obligatorios faltantes, portales a mapas inexistentes, .toml mal
// formados) se informan por stderr y se omiten, no impiden que arranque el servidor.
class CatalogoMundos {
private:
    std::map<std::string, GestorMapas> mundos;

    void cargar_mundos(const std::string& directorio, uint8_t camas_minimas);

public:
    // camas_minimas: cuantas camas tiene que tener la cabana (una por jugador, o sea el maximo de
    // jugadores por partida).
    // Lanza std::runtime_error si el directorio no existe o no hay ningun mundo valido
    CatalogoMundos(const std::string& directorio, uint8_t camas_minimas);

    CatalogoMundos(const CatalogoMundos&) = delete;
    CatalogoMundos& operator=(const CatalogoMundos&) = delete;

    bool existe(const std::string& nombre) const;

    // Lanza std::invalid_argument si el mundo no existe
    const GestorMapas& get(const std::string& nombre) const;

    std::vector<std::string> nombres() const;

    // Devuelve los problemas que tiene un conjunto de mapas para ser un mundo jugable.
    // Si esta vacio, el mundo es valido (ver ValidadorMundo para el detalle).
    static std::vector<std::string> validar_mundo(const std::unordered_map<std::string, Mapa>& mapas,
                                                  uint8_t camas_minimas);
};

#endif
