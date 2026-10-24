#ifndef TILE_H
#define TILE_H

enum TipoTerreno { PASTO_1, PASTO_2, PISO_ADOQUIN, AGUA, TIERRA, TIERRA_CULTIVABLE, PISO_CAVERNA };

struct Tile {
    TipoTerreno tipo;
    bool transitable;
};

#endif
