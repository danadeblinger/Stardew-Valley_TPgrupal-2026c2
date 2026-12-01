#ifndef TOOL_H
#define TOOL_H

#include "editor/definiciones_de_mapa.h"

class Tool {
protected:
public:
    Tool() = default;
    Tool(const Tool&) = delete;
    Tool& operator=(const Tool&) = delete;
    virtual ~Tool() = default;

    //x e y son coordenadas del tile.
    //La accion principal es la del clic izquierdo
    virtual void accion_principal(int x, int y, Mapa& mapa) = 0;
    //La accion secundaria es la del clic derecho
    virtual void accion_secundaria(int x, int y, Mapa& mapa) = 0;
};

#endif
