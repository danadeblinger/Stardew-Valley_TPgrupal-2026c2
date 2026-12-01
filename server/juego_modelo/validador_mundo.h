#ifndef VALIDADOR_MUNDO_H
#define VALIDADOR_MUNDO_H

#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/common_constantes.h"
#include "server/juego_modelo/mapas/estructura/mapa.h"

// Decide si un conjunto de mapas (los .toml de la carpeta de un mundo) alcanza para ser un mundo
// jugable. Lo usa el CatalogoMundos al cargar los mundos del servidor.
//
// Verifica:
//  - estan los 5 mapas obligatorios y la granja, la cabana y la caverna tienen el tipo correcto
//  - los portales tienen tamaño, estan dentro del mapa y llevan a un punto dentro de un mapa
//    que existe (la escalera de la caverna no cambia de mapa, no se le exige destino)
//  - granja, cabana y caverna tienen aparicion, y ninguna aparicion queda fuera del mapa
//  - la cabana tiene camas para todos los jugadores
//  - estan los 4 comerciantes y los 5 sets del centro comunitario
//  - la caverna tiene escalera y salida
//  - todos los mapas se alcanzan caminando desde la granja
class ValidadorMundo {
private:
    using Mapas = std::unordered_map<std::string, Mapa>;

    // Los nombres son los que se usan en los .toml
    struct NpcRequerido {
        TipoObjeto tipo;
        const char* nombre;
    };

    struct SetRequerido {
        IdSet id;
        const char* nombre;
    };

    // Nombres que el resto del servidor busca por nombre (ver NOMBRE_MAPA_INICIAL,
    // NOMBRE_MAPA_DESPERTAR, el centro comunitario, etc.)
    static constexpr std::array<const char*, 5> MAPAS_OBLIGATORIOS = {
            NOMBRE_MAPA_GRANJA, NOMBRE_MAPA_INTERIOR_CABANA, NOMBRE_MAPA_PUEBLO,
            NOMBRE_MAPA_CENTRO_COMUNITARIO, NOMBRE_MAPA_CAVERNA};

    static constexpr std::array<NpcRequerido, 4> NPCS_REQUERIDOS = {
            NpcRequerido{TipoObjeto::NPC_MARNIE, "marnie"},
            NpcRequerido{TipoObjeto::NPC_CLINT, "clint"},
            NpcRequerido{TipoObjeto::NPC_PIERRE, "pierre"},
            NpcRequerido{TipoObjeto::NPC_ROBIN, "robin"}};

    static constexpr std::array<SetRequerido, 5> SETS_REQUERIDOS = {
            SetRequerido{IdSet::CULTIVOS, "cultivos"}, SetRequerido{IdSet::METALES, "metales"},
            SetRequerido{IdSet::ANIMALES, "animales"}, SetRequerido{IdSet::PELEA, "pelea"},
            SetRequerido{IdSet::DINERO, "dinero"}};

    const Mapas& mapas;
    const uint8_t camas_minimas;
    std::vector<std::string> errores;

    const Mapa* buscar(const char* nombre) const;

    static float ancho_en_pixeles(const Mapa& mapa);
    static float alto_en_pixeles(const Mapa& mapa);
    static bool posicion_dentro(const Mapa& mapa, const Posicion& pos);
    static bool zona_dentro(const Mapa& mapa, const Hitbox& zona);

    // "(x, y)" en tiles, para que el mensaje se pueda ubicar en el editor
    static std::string en_tiles(const Posicion& pos);

    void validar_mapas_obligatorios();
    void validar_tipos();
    void validar_portales();
    void validar_apariciones();
    void validar_camas();
    void validar_npcs();
    void validar_sets();
    void validar_caverna();
    void validar_alcanzabilidad();

public:
    // camas_minimas: cuantas camas tiene que tener la cabana (una por jugador, o sea el maximo de
    // jugadores por partida). Los mapas tienen que seguir vivos mientras se use el validador.
    ValidadorMundo(const Mapas& mapas, uint8_t camas_minimas);

    // Devuelve los problemas del mundo ordenados alfabeticamente. Si esta vacio, el mundo es valido
    std::vector<std::string> validar();
};

#endif
